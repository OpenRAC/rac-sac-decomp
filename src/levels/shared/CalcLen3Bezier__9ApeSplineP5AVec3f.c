/* CalcLen3Bezier__9ApeSplineP5AVec3f -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the length of a cubic Bezier curve: that of the lines between its control points
 * when the curve is flat enough for the tolerance, or else the sum of its two halves. The retail
 * code also runs the empty loop that constructs the arrays of control points.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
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

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ float VecLength(const AVec3 *a)
{
    return EeSqrt(VecDot(a, a));
}

extern void Split3Bezier__9ApeSplineP5AVec3N21(const AVec3 *control, AVec3 *first, AVec3 *second);

/* The empty constructors of two arrays of vectors. */
static __inline__ void ConstructVectors(int arrays)
{
    do {
        int last = 3;

        do {
            last--;
        } while (last != -1);
        arrays--;
    } while (arrays != -1);
}

static __inline__ float Distance(const AVec3 *a, const AVec3 *b)
{
    AVec3 offset;

    VecDifference(&offset, a, b);
    return VecLength(&offset);
}

float CalcLen3Bezier__9ApeSplineP5AVec3f(const AVec3 *control, float tolerance)
{
    float length = 0.0f;
    float excess;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        length += Distance(&control[i + 1], &control[i]);
    }
    excess = length - Distance(&control[3], &control[0]);
    if (excess * excess > tolerance) {
        AVec3 half[2][4];
        float halfTolerance;
        float firstLength;

        ConstructVectors(1);
        Split3Bezier__9ApeSplineP5AVec3N21(control, half[0], half[1]);
        halfTolerance = tolerance * 0.5f;
        halfTolerance = halfTolerance > 0.00001f ? halfTolerance : 0.00001f;
        firstLength = CalcLen3Bezier__9ApeSplineP5AVec3f(half[0], halfTolerance);
        return firstLength + CalcLen3Bezier__9ApeSplineP5AVec3f(half[1], halfTolerance);
    }
    return length;
}
