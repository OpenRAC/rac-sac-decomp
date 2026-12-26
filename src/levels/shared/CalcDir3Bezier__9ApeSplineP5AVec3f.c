/* CalcDir3Bezier__9ApeSplineP5AVec3f -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the direction of a cubic Bezier curve at a parameter, which is kept a little inside
 * the range from 0 to 1. The retail code also stores the four weights and the parts of the sum on
 * the stack, where nothing reads them.
 */

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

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

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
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

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static __inline__ void VecNormalize(AVec3 *vec)
{
    float scale = 1.0f;

    scale = EeRsqrt(scale, VecDot(vec, vec));
    __aml__5AVec3f(vec, scale);
}

AVec3 *CalcDir3Bezier__9ApeSplineP5AVec3f(AVec3 *result, const AVec3 *control, float t)
{
    float weight[4];
    AVec3 direction;
    float s;

    t = t > 0.0001f ? t : 0.0001f;
    t = t < 0.9999f ? t : 0.9999f;
    s = 1.0f - t;
    weight[0] = 3.0f * t * t;
    weight[1] = 6.0f * t * s - 3.0f * t * t;
    weight[2] = 3.0f * s * s - 6.0f * t * s;
    weight[3] = -(3.0f * s * s);
    {
        AVec3 sum3;
        AVec3 sum2;
        AVec3 part3;
        AVec3 part2;
        AVec3 part1;
        AVec3 part0;

        VecScaled(&part3, &control[3], weight[0]);
        VecScaled(&part2, &control[2], weight[1]);
        VecSum(&sum2, &part3, &part2);
        VecScaled(&part1, &control[1], weight[2]);
        VecSum(&sum3, &sum2, &part1);
        VecScaled(&part0, &control[0], weight[3]);
        VecSum(&direction, &sum3, &part0);
    }
    VecNormalize(&direction);
    VecCopy(result, &direction);
    return result;
}
