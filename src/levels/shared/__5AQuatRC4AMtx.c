/* __5AQuatRC4AMtx -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the rotation quaternion of a matrix. Starts from w when the trace is positive, otherwise
 * from the largest of x, y and z, so that the division stays accurate.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct AQuat {
    float x, y, z, w;
} AQuat;

typedef struct AMtx {
    float m[4][4];
} AMtx;

AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *mtx)
{
    float xx = mtx->m[0][0];
    float yy = mtx->m[1][1];
    float zz = mtx->m[2][2];
    float trace = xx + yy + zz;

    if (trace > 0.0f) {
        float s = EeSqrt(trace + 1.0f) * 0.5f;
        float k;

        self->w = s;
        k = 0.25f / s;
        self->x = (mtx->m[1][2] - mtx->m[2][1]) * k;
        self->y = (mtx->m[2][0] - mtx->m[0][2]) * k;
        self->z = (mtx->m[0][1] - mtx->m[1][0]) * k;
    } else if (xx > yy && xx > zz) {
        float s = EeSqrt(xx - yy - zz + 1.0f) * 0.5f;
        float k;

        self->x = s;
        k = 0.25f / s;
        self->y = (mtx->m[1][0] + mtx->m[0][1]) * k;
        self->z = (mtx->m[2][0] + mtx->m[0][2]) * k;
        self->w = (mtx->m[1][2] - mtx->m[2][1]) * k;
    } else if (yy > zz) {
        float s = EeSqrt(yy - xx - zz + 1.0f) * 0.5f;
        float k;

        self->y = s;
        k = 0.25f / s;
        self->x = (mtx->m[1][0] + mtx->m[0][1]) * k;
        self->z = (mtx->m[2][1] + mtx->m[1][2]) * k;
        self->w = (mtx->m[2][0] - mtx->m[0][2]) * k;
    } else {
        float s = EeSqrt(zz - xx - yy + 1.0f) * 0.5f;
        float k;

        self->z = s;
        k = 0.25f / s;
        self->x = (mtx->m[2][0] + mtx->m[0][2]) * k;
        self->y = (mtx->m[2][1] + mtx->m[1][2]) * k;
        self->w = (mtx->m[0][1] - mtx->m[1][0]) * k;
    }
    return self;
}
