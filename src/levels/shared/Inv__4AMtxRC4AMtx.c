/* Inv__4AMtxRC4AMtx -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the matrix to the inverse of another one, whose axes are perpendicular and of length one.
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

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

extern AMtx *Transpose__4AMtxRC4AMtx(AMtx *self, const AMtx *mtx);
extern AVec3 *Mul33__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *vec, const AMtx *mtx);

AMtx *Inv__4AMtxRC4AMtx(AMtx *self, const AMtx *mtx)
{
    AVec3 offset;

    Transpose__4AMtxRC4AMtx(self, mtx);
    EeVuStore(&offset, EeVuNeg(EeVuLoad(&mtx->r[3])));
    Mul33__5AVec3RC5AVec3RC4AMtx(&self->r[3], &offset, self);
    return self;
}
