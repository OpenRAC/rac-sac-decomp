/* InvMul33__5AVec3RC5AVec3RC4AMtx -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates a vector by the inverse of a matrix whose axes are perpendicular and of length one.
 */

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

/* A vector and a matrix of the engine, aligned to 16 bytes. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

AVec3 *InvMul33__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *vec, const AMtx *mtx)
{
    self->x = VecDot(vec, &mtx->r[0]);
    self->y = VecDot(vec, &mtx->r[1]);
    self->z = VecDot(vec, &mtx->r[2]);
    return self;
}
