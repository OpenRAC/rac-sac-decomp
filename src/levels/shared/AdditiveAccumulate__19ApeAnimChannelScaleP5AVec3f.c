/* AdditiveAccumulate__19ApeAnimChannelScaleP5AVec3f -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the accumulated scale by the scale of the channel, brought nearer to one
 * by the weight. The retail code also stores the four vectors of the calculation in temporaries on
 * the stack that it never reads.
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

static __inline__ vfreg EeVuMul(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmul.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times a float, then every component of a minus a float, each in three
   instructions: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

static __inline__ vfreg EeVuSubFloat(vfreg a, float s)
{
    int t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vsubx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

typedef struct ApeAnimChannelVector {
    int unk_00[3];              /* 0x00 */
    unsigned char valid;        /* 0x0C */
    int unk_10[8];              /* 0x10 */
    AVec3 value;                /* 0x30 */
    AVec3 base;                 /* 0x40 */
} ApeAnimChannelVector;

/* The operators that return a vector: the result is written through out. */
static __inline__ void VecSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

static __inline__ void VecSetProduct(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuMul(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

extern const AVec3 _10AVec3Const$ONE;

void AdditiveAccumulate__19ApeAnimChannelScaleP5AVec3f(const ApeAnimChannelVector *self, AVec3 *scale, float weight)
{
    AVec3 factor;
    AVec3 weighted;
    AVec3 delta;

    EeVuStore(&delta, EeVuSubFloat(EeVuLoad(&self->value), 1.0f));
    VecScaled(&weighted, &delta, weight);
    VecSum(&factor, &_10AVec3Const$ONE, &weighted);
    VecSetProduct(scale, &factor, scale);
}
