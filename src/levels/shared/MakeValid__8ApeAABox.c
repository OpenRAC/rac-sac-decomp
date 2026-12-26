/* MakeValid__8ApeAABox -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes sure that the box is not empty: its size becomes at least 0.005 in every direction. As in the
 * retail code, the corner and the two temporary results are also stored on the stack and never read there.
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

static __inline__ vfreg EeVuMax(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmax.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The x component of b added to every component of a. */
static __inline__ vfreg EeVuAddX(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vaddx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(b));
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

typedef struct ApeAABox {
    AVec3 lo;                   /* 0x00 */
    AVec3 hi;                   /* 0x10 */
} ApeAABox;

/* The assignments: the result is built in a temporary, then copied to out. */
static __inline__ void VecSetMax(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuMax(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

/* A number added to every component. */
static __inline__ void VecSetRaised(AVec3 *out, const AVec3 *a, float amount)
{
    AVec3 result;

    EeVuStore(&result, EeVuAddX(EeVuLoad(a), EeVuFromFloat(amount)));
    EeVuStore(out, EeVuLoad(&result));
}

void MakeValid__8ApeAABox(ApeAABox *self)
{
    AVec3 corner;

    EeVuStore(&corner, EeVuLoad(&self->lo));
    VecSetRaised(&corner, &corner, 0.005f);
    VecSetMax(&self->hi, &self->hi, &corner);
}
