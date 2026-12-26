/* Normalize__4AMtxRC4AMtx -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the matrix to another one whose three axes are brought to length one. The position is copied.
 */

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

/* A vector of four floats, aligned to 16 bytes. A vfreg is the 128-bit integer that a copy of it goes
   through. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lq and sq. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__ml__FRC5AVec3f(AVec3 *result, const AVec3 *a, float scale);
extern AVec3 *__as__5AVec3RC5AVec3(AVec3 *self, const AVec3 *a);

static __inline__ AVec3 *VecUnit(AVec3 *result, const AVec3 *a)
{
    __ml__FRC5AVec3f(result, a, EeRsqrt(1.0f, VecDot(a, a)));
    return result;
}

AMtx *Normalize__4AMtxRC4AMtx(AMtx *self, const AMtx *mtx)
{
    AVec3 axis;

    __as__5AVec3RC5AVec3(&self->r[0], VecUnit(&axis, &mtx->r[0]));
    __as__5AVec3RC5AVec3(&self->r[1], VecUnit(&axis, &mtx->r[1]));
    __as__5AVec3RC5AVec3(&self->r[2], VecUnit(&axis, &mtx->r[2]));
    VecCopy(&self->r[3], &mtx->r[3]);
    return self;
}
