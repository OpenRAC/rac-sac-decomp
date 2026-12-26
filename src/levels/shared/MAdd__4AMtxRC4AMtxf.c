/* MAdd__4AMtxRC4AMtxf -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds another matrix, multiplied by a number, to the matrix.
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

/* base + a * s, with the x component of s, through the accumulator. */
static __inline__ vfreg EeVuMAddX(vfreg base, vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vadda.xyzw ACC,$vf0,%1\n\tvmaddx.xyzw %0,%2,%3x" : "=j"(r) : "j"(base), "j"(a), "j"(s));
    return r;
}

static __inline__ void VecAddScaled(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMAddX(EeVuLoad(out), EeVuLoad(a), EeVuFromFloat(scale)));
    EeVuStore(out, EeVuLoad(&result));
}

AMtx *MAdd__4AMtxRC4AMtxf(AMtx *self, const AMtx *mtx, float scale)
{
    VecAddScaled(&self->r[0], &mtx->r[0], scale);
    VecAddScaled(&self->r[1], &mtx->r[1], scale);
    VecAddScaled(&self->r[2], &mtx->r[2], scale);
    VecAddScaled(&self->r[3], &mtx->r[3], scale);
    return self;
}
