/* Split3Bezier__9ApeSplineP5AVec3N21 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits the control points of a cubic Bezier curve into those of its two halves. The point
 * that both halves share is the middle of the two inner control points.
 * The retail code also stores each sum and each half of a sum on the stack and never reads them back.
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

static __inline__ void VecSetMiddle(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 half;
    AVec3 sum;

    VecSum(&sum, a, b);
    VecScaled(&half, &sum, 0.5f);
    EeVuStore(out, EeVuLoad(&half));
}

void Split3Bezier__9ApeSplineP5AVec3N21(const AVec3 *control, AVec3 *first, AVec3 *second)
{
    VecCopy(&first[0], &control[0]);
    VecSetMiddle(&first[1], &control[0], &control[1]);
    VecSetMiddle(&first[3], &control[1], &control[2]);
    VecSetMiddle(&first[2], &first[1], &first[3]);
    EeVuStore(&second[0], EeVuLoad(&first[3]));
    VecSetMiddle(&second[2], &control[2], &control[3]);
    VecSetMiddle(&second[1], &second[0], &second[2]);
    VecCopy(&second[3], &control[3]);
}
