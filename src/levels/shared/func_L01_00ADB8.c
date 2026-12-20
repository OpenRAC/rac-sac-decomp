/* func_L01_00ADB8 -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_001E20.c (commit 3470a58cb).
 */

extern float sqrtf(float x);
extern float asinf(float x);
extern float atan2f(float y, float x);
extern float fabsf(float x);

extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(float *out, void *m, float *in, int flag);

void func_L01_00ADB8(float *p, void *m, float *q, float *out1, float *out2, float fa, float fb)
{
    float d[4];
    float v[4];
    float n[4];
    float len;
    float inv;
    float pitch;
    float hi;
    float lo;

    d[0] = p[0] - q[0];
    d[1] = p[1] - q[1];
    d[2] = p[2] - q[2];
    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(v, m, d, 0);
    len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    inv = 1.0f / len;
    n[0] = inv * v[0];
    n[1] = inv * v[1];
    n[2] = inv * v[2];
    pitch = asinf(n[1]);
    hi = fabsf(pitch + 1.4137166738510132f);
    pitch -= 1.4137166738510132f;
    pitch += hi;
    lo = fabsf(2.8274333477020264f - pitch);
    pitch += 2.8274333477020264f;
    pitch -= lo;
    pitch = pitch * 0.25f;
    *out2 = atan2f(fb, fa) - pitch;
    *out1 = atan2f(n[2], n[0]);
}
