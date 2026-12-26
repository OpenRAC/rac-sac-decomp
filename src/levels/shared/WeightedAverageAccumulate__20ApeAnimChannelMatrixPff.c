/* WeightedAverageAccumulate__20ApeAnimChannelMatrixPff -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the matrix of the channel, times its weight, to the sum of a weighted average. Each
 * element is added to every component of its own row. The retail code also stores each result in
 * a temporary on the stack that is never read.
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

/* The x component of b added to every component of a. */
static __inline__ vfreg EeVuAddX(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vaddx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef struct ApeAnimChannelMatrix {
    int unk_00[12];             /* 0x00 */
    float value[4][4];          /* 0x30 */
} ApeAnimChannelMatrix;

static __inline__ void VecRaise(AVec3 *vec, float amount)
{
    AVec3 result;

    EeVuStore(&result, EeVuAddX(EeVuLoad(vec), EeVuFromFloat(amount)));
    EeVuStore(vec, EeVuLoad(&result));
}

void WeightedAverageAccumulate__20ApeAnimChannelMatrixPff(const ApeAnimChannelMatrix *self, float *sum, float weight)
{
    const float (*values)[4] = self->value;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        AVec3 *row = (AVec3 *)(i * 64 + (int)sum);
        const float *value = values[i];

        for (j = 0; j < 3; j++) {
            AVec3 *out = &row[j];
            float amount = value[j] * weight;

            VecRaise(out, amount);
        }
    }
}
