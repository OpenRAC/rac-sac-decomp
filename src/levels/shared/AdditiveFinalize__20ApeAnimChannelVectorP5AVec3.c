/* AdditiveFinalize__20ApeAnimChannelVectorP5AVec3 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the additive blend of a vector channel: the value of the channel becomes
 * its base plus the accumulated vector, and the channel is marked valid.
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

typedef struct ApeAnimChannelVector {
    int unk_00[3];              /* 0x00 */
    unsigned char valid;        /* 0x0C */
    int unk_10[8];              /* 0x10 */
    AVec3 value;                /* 0x30 */
    AVec3 base;                 /* 0x40 */
} ApeAnimChannelVector;

/* The assignments: the result is built in a temporary, then copied to out. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

void AdditiveFinalize__20ApeAnimChannelVectorP5AVec3(ApeAnimChannelVector *self, const AVec3 *sum)
{
    VecSetSum(&self->value, sum, &self->base);
    self->valid = 1;
}
