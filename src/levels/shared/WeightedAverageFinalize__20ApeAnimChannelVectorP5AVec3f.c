/* WeightedAverageFinalize__20ApeAnimChannelVectorP5AVec3f -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the weighted average of a vector channel: the value of the channel becomes the sum
 * divided by the total weight, unless that weight is zero. The channel is marked valid.
 *
 * As in the retail code, the undivided sum is stored in the channel first and then overwritten,
 * and the result is also stored in a temporary on the stack that is never read.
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

/* Every component of a times the x component of s. */
static __inline__ vfreg EeVuMulX(vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(s));
    return r;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

typedef struct ApeAnimChannelVector {
    int unk_00[3];              /* 0x00 */
    unsigned char valid;        /* 0x0C */
    int unk_10[8];              /* 0x10 */
    AVec3 value;                /* 0x30 */
    AVec3 base;                 /* 0x40 */
} ApeAnimChannelVector;

static __inline__ void VecSetScaled(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(a), EeVuFromFloat(scale)));
    EeVuStore(out, EeVuLoad(&result));
}

void WeightedAverageFinalize__20ApeAnimChannelVectorP5AVec3f(ApeAnimChannelVector *self, const AVec3 *sum, float weight)
{
    if (weight != 0.0f) {
        EeVuStore(&self->value, EeVuLoad(sum));
        VecSetScaled(&self->value, &self->value, 1.0f / weight);
    }
    self->valid = 1;
}
