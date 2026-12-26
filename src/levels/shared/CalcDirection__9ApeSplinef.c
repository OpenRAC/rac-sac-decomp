/* CalcDirection__9ApeSplinef -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the direction of the spline at a parameter that runs over all its segments. The retail
 * code also runs the empty loop that constructs the array of control points.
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
    int unk_30[4];              /* 0x30 */
} SplineKnot;

typedef struct ApeSpline {
    int unk_00[9];              /* 0x00 */
    SplineKnot *knots;          /* 0x24 */
} ApeSpline;

extern int FindSegment__9ApeSplinefRf(const ApeSpline *self, float t, float *rest);
extern AVec3 *CalcDir3Bezier__9ApeSplineP5AVec3f(AVec3 *result, const AVec3 *control, float t);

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

AVec3 *CalcDirection__9ApeSplinef(AVec3 *result, const ApeSpline *self, float t)
{
    AVec3 control[4];
    float rest;

    ConstructVectors(3);
    rest = 0.0f;
    GetControlPoints(control, &self->knots[FindSegment__9ApeSplinefRf(self, t, &rest)]);
    CalcDir3Bezier__9ApeSplineP5AVec3f(result, control, rest);
    return result;
}
