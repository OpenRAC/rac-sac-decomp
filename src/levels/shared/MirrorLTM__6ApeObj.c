/* MirrorLTM__6ApeObj -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the first axis of the local matrix of the object around, which mirrors the object.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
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

/* The assignment: the result is built in a temporary, then copied to out. The stored temporary is never
   read again, as in the retail code. */
static __inline__ void VecSetScaled(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(a), EeVuFromFloat(scale)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct ApeObj {
    int unk_00[20];             /* 0x00 */
    AMtx ltm;                   /* 0x50 */
} ApeObj;

void MirrorLTM__6ApeObj(ApeObj *self)
{
    VecSetScaled(&self->ltm.r[0], &self->ltm.r[0], -1.0f);
}
