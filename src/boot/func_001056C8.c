/* func_001056C8 -- 204 bytes.
 *
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3.c.
 */

extern float func_0017A9B8(float x);   /* cosf */

void func_001056C8(float *out, float *in, float angle)
{
    float h = angle * 0.5f;
    float s = func_0017A9B8(h);
    float c = __builtin_sqrtf(1.0f - s * s);

    if (h < 0.0f)
        c = -c;
    out[0] = in[0] * c;
    out[1] = in[1] * c;
    out[2] = in[2] * c;
    out[3] = s;
}
