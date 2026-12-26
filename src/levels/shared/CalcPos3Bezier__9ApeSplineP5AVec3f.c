/* CalcPos3Bezier__9ApeSplineP5AVec3f -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the point of a cubic Bezier curve at a parameter from 0 to 1. The retail code also
 * stores the four weights and the parts of the sum on the stack, where nothing reads them.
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

/* Every component of a times a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

/* The operators that return a vector: the result is written through out. */
static __inline__ void VecSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

AVec3 *CalcPos3Bezier__9ApeSplineP5AVec3f(AVec3 *result, const AVec3 *control, float t)
{
    float weight[4];
    AVec3 sum3;
    AVec3 sum2;
    AVec3 part3;
    AVec3 part2;
    AVec3 part1;
    AVec3 part0;

    weight[0] = t * t * t;
    weight[1] = 3.0f * t * t * (1.0f - t);
    weight[2] = 3.0f * t * ((1.0f - t) * (1.0f - t));
    weight[3] = (1.0f - t) * (1.0f - t) * (1.0f - t);
    VecScaled(&part3, &control[3], weight[0]);
    VecScaled(&part2, &control[2], weight[1]);
    VecSum(&sum2, &part3, &part2);
    VecScaled(&part1, &control[1], weight[2]);
    VecSum(&sum3, &sum2, &part1);
    VecScaled(&part0, &control[0], weight[3]);
    VecSum(result, &sum3, &part0);
    return result;
}
