/* Mul__4AMtxRC4AMtxRC5AVec3 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a matrix by a vector, component by component. The four rows of the result are
 * computed from the first row of the source matrix, as in the retail code.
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

static __inline__ vfreg EeVuMul(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmul.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The assignment: the result is built in a temporary, then copied to out. The stored temporary is never
   read again, as in the retail code. */
static __inline__ void VecSetProduct(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuMul(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

AMtx *Mul__4AMtxRC4AMtxRC5AVec3(AMtx *self, const AMtx *mtx, const AVec3 *scale)
{
    VecSetProduct(&self->r[0], &mtx->r[0], scale);
    VecSetProduct(&self->r[1], &mtx->r[0], scale);
    VecSetProduct(&self->r[2], &mtx->r[0], scale);
    VecSetProduct(&self->r[3], &mtx->r[0], scale);
    return self;
}
