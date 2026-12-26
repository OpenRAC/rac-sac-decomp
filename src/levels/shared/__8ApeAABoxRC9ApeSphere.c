/* __8ApeAABoxRC9ApeSphere -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the box around a sphere. The retail code also stores each corner in a temporary on
 * the stack that is never read.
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

/* A float added to every component of a: one register holds the float, then the result. */
static __inline__ vfreg EeVuAddFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vaddx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

/* A float taken from every component of a: one register holds the float, then the result. */
static __inline__ vfreg EeVuSubFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vsubx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

typedef struct ApeAABox {
    AVec3 lo;                   /* 0x00 */
    AVec3 hi;                   /* 0x10 */
} ApeAABox;

typedef struct ApeSphere {
    float x;                    /* 0x00: center */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float radius;               /* 0x0C */
} __attribute__((aligned(16))) ApeSphere;

/* A number added to, or taken from, every component. */
static __inline__ void VecSetRaised(AVec3 *out, const AVec3 *a, float amount)
{
    AVec3 result;

    EeVuStore(&result, EeVuAddFloat(EeVuLoad(a), amount));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ void VecSetLowered(AVec3 *out, const AVec3 *a, float amount)
{
    AVec3 result;

    EeVuStore(&result, EeVuSubFloat(EeVuLoad(a), amount));
    EeVuStore(out, EeVuLoad(&result));
}

ApeAABox *__8ApeAABoxRC9ApeSphere(ApeAABox *self, const ApeSphere *sphere)
{
    VecSetLowered(&self->lo, (const AVec3 *)sphere, sphere->radius);
    VecSetRaised(&self->hi, (const AVec3 *)sphere, sphere->radius);
    return self;
}
