/* CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the parameter of the point of the spline that is nearest to a position, between two
 * knots. The segment and the distance are given back too when they are asked for. The retail code
 * also runs the empty loop that constructs the array of control points, and stores the two
 * sums in a temporary on the stack that it does not read again.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* The assignments: the result is built in a temporary, then copied to out. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct SplineKnot {
    AVec3 position;             /* 0x00 */
    AVec3 tangentIn;            /* 0x10 */
    AVec3 tangentOut;           /* 0x20 */
    float parameter;            /* 0x30 */
} SplineKnot;

/* 0x40 */

typedef struct ApeSpline {
    int unk_00[8];              /* 0x00 */
    unsigned int closed : 1;    /* 0x20 */
    unsigned int unk_20 : 15;
    unsigned int count : 16;    /* 0x22 */
    SplineKnot *knots;          /* 0x24 */
    float length;               /* 0x28 */
    int unk_2C;                 /* 0x2C */
} ApeSpline;

/* The empty constructors of an array of vectors. */
static __inline__ void ConstructVectors(int last)
{
    do {
        last--;
    } while (last != -1);
}

/* The four control points of the curve between two knots. */
static __inline__ void GetControlPoints(AVec3 *control, const SplineKnot *knot)
{
    VecCopy(&control[0], &knot[0].position);
    VecSetSum(&control[1], &knot[0].position, &knot[0].tangentOut);
    VecSetSum(&control[2], &knot[1].position, &knot[1].tangentIn);
    VecCopy(&control[3], &knot[1].position);
}

extern "C" unsigned char _9ApeSpline$s_nSubDiv;

extern "C" float CalcTByPos3Bezier__9ApeSplineP5AVec3RC5AVec3RfUi(const AVec3 *control, const AVec3 *position, float *distance, unsigned int steps);

extern "C" float CalcTByPosSubset__9ApeSplineRC5AVec3UiUiPUiPf(const ApeSpline *self, const AVec3 *position, unsigned int first,
    unsigned int last, unsigned int *segment, float *distance)
{
    float nearest = 3.40282347e+38f;
    unsigned int nearestSegment = 0xFFFFFFFF;
    float nearestT = 0.0f;
    unsigned int i;

    for (i = first; i < last; i++) {
        AVec3 control[4];
        float segmentDistance;
        float t;

        ConstructVectors(3);
        GetControlPoints(control, &self->knots[i]);
        t = CalcTByPos3Bezier__9ApeSplineP5AVec3RC5AVec3RfUi(control, position, &segmentDistance, _9ApeSpline$s_nSubDiv);
        if (segmentDistance < nearest) {
            nearest = segmentDistance;
            nearestSegment = i;
            nearestT = self->knots[i].parameter + t * (self->knots[i + 1].parameter - self->knots[i].parameter);
            nearestT = (nearestT <? 1.0f) >? 0.0f;   /* kept between 0 and 1 */
        }
    }
    if (distance != 0) {
        *distance = nearest;
    }
    if (segment != 0) {
        *segment = nearestSegment;
    }
    return nearestT;
}
