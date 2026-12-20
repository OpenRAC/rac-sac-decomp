/* IntersectDownRayWithUniformOBB__FPfP4VEC3PC4VEC3fT2N42f -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_11C300.c (commit 3470a58cb).
 */

extern float sqrtf(float x);
extern int IntersectRayWithOBBInternal__FPfP4VEC3PC4VEC3T2fT2N42(void *a0, float *out, void *a2, float *u, void *a3, float *x,
                       float *t1, float *t2, float *t3, float f12, float f13);

static __inline__ void Set3(float *d, float a, float b, float c)
{
    d[0] = a;
    d[1] = b;
    d[2] = c;
}

int IntersectDownRayWithUniformOBB__FPfP4VEC3PC4VEC3fT2N42f(void *a0, float *out, void *a2, void *a3, float *p4, float *p5,
                float *p6, float *p7, float f12, float scale)
{
    float u[3];
    float x[3];
    float w[3];
    float inv;

    Set3(u, -p5[1], -p6[1], -p7[1]);
    Set3(x, scale * p4[0], scale * p4[1], scale * p4[2]);
    if (IntersectRayWithOBBInternal__FPfP4VEC3PC4VEC3T2fT2N42(a0, w, a2, u, a3, x, p5, p6, p7, f12, scale) == 0)
        return 0;
    inv = 1.0f / sqrtf(scale);
    Set3(out, inv * w[0], inv * w[1], inv * w[2]);
    return 1;
}
