/* NavCollision_GetLocalDir__FPC12NavCollisionP4VEC2PC4VEC4PC4VEC3 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1CE508.c (commit 3470a58cb).
 */

extern float sqrtf(float x);
extern void VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(float *m, float *src, int flag);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(float *dst, float *m, float *src);

void NavCollision_GetLocalDir__FPC12NavCollisionP4VEC2PC4VEC4PC4VEC3(float *p, float *out, float *a, float *b)
{
    float v[3];
    float m[12];
    float len;
    float inv;

    v[0] = b[0] - a[0];
    v[1] = b[1] - a[1];
    v[2] = b[2] - a[2];
    VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(m, p, 0);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(v, m, v);
    len = sqrtf(v[0] * v[0] + v[2] * v[2]);
    inv = 1.0f / len;
    out[0] = inv * v[0];
    out[1] = inv * v[2];
}
