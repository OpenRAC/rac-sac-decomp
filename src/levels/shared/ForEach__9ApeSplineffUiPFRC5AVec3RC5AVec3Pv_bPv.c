/* ForEach__9ApeSplineffUiPFRC5AVec3RC5AVec3Pv_bPv -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls a function with evenly spaced points of the spline and their directions, until it
 * returns false or the last point is reached. A closed spline continues at its start. The retail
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

/* The four control points of the curve that ends at a knot. */
static __inline__ void GetControlPoints(AVec3 *control, const ApeSpline *self, unsigned int knot)
{
    VecCopy(&control[0], &self->knots[knot - 1].position);
    VecSetSum(&control[1], &self->knots[knot - 1].position, &self->knots[knot - 1].tangentOut);
    VecSetSum(&control[2], &self->knots[knot].position, &self->knots[knot].tangentIn);
    VecCopy(&control[3], &self->knots[knot].position);
}

extern AVec3 *CalcPos3Bezier__9ApeSplineP5AVec3f(AVec3 *result, const AVec3 *control, float t);
extern AVec3 *CalcDir3Bezier__9ApeSplineP5AVec3f(AVec3 *result, const AVec3 *control, float t);

void ForEach__9ApeSplineffUiPFRC5AVec3RC5AVec3Pv_bPv(const ApeSpline *self, float start, float end, unsigned int steps,
    int (*function)(const AVec3 *position, const AVec3 *direction, void *data), void *data)
{
    AVec3 control[4];
    float t;
    float step;
    unsigned int i;
    unsigned int knot;

    if (self->count < 2) {
        return;
    }
    t = start;
    knot = 1;
    step = (end - start) / steps;
    ConstructVectors(3);
    i = 0;
    do {
        while (t <= self->knots[knot].parameter && i <= steps) {
            float rest;

            GetControlPoints(control, self, knot);
            rest = (t - self->knots[knot - 1].parameter) / (self->knots[knot].parameter - self->knots[knot - 1].parameter);
            {
                AVec3 position;
                AVec3 direction;

                CalcPos3Bezier__9ApeSplineP5AVec3f(&position, control, rest);
                CalcDir3Bezier__9ApeSplineP5AVec3f(&direction, control, rest);
                if (!function(&position, &direction, data)) {
                    return;
                }
            }
            i++;
            t += step;
        }
        knot++;
        if (knot >= self->count) {
            if (!self->closed) {
                return;
            }
            knot = 0;
            t -= (int)t;
        }
    } while (i <= steps);
}
