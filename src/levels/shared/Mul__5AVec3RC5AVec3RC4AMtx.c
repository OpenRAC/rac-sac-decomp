/* Mul__5AVec3RC5AVec3RC4AMtx -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms a point by a matrix. The result is built in a temporary, then copied; the stored
 * temporary is never read again, as in the retail code. Only x, y and z are computed: the fourth
 * component of the result is what its register held before.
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

/* Vector v through the three axes of a matrix, with the translation row added; the accumulator ties the
   instructions together. */
static __inline__ vfreg EeVuTransform(vfreg v, vfreg r0, vfreg r1, vfreg r2, vfreg r3)
{
    vfreg r;

    __asm__("vmulaw.xyz ACC,%5,$vf0w\n\tvmaddax.xyz ACC,%2,%1x\n\tvmadday.xyz ACC,%3,%1y\n\tvmaddz.xyz %0,%4,%1z"
            : "=j"(r) : "j"(v), "j"(r0), "j"(r1), "j"(r2), "j"(r3));
    return r;
}

AVec3 *Mul__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *point, const AMtx *mtx)
{
    AVec3 result;

    EeVuStore(&result, EeVuTransform(EeVuLoad(point), EeVuLoad(&mtx->r[0]), EeVuLoad(&mtx->r[1]), EeVuLoad(&mtx->r[2]), EeVuLoad(&mtx->r[3])));
    EeVuStore(self, EeVuLoad(&result));
    return self;
}
