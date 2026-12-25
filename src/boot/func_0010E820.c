/* func_0010E820 -- 600 bytes.
 *
 * Builds two perpendicular unit vectors from a pair of input vectors.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_LookLeftUpAt__FP4VEC3T0PC4VEC3T2.c.
 */

extern float sqrtf(float);

static inline int normalize3(float *v)
{
    float len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len2 < 9.5367432e-7f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    v[0] = inv * v[0];
    v[1] = inv * v[1];
    v[2] = inv * v[2];
    return 1;
}

void func_0010E820(float *out1, float *out2, float *v, float *u)
{
    float w[4];
    float n[4];

    n[0] = v[1] * u[2] - v[2] * u[1];
    n[1] = v[2] * u[0] - v[0] * u[2];
    n[2] = v[0] * u[1] - v[1] * u[0];
    if (normalize3(n)) {
        w[0] = n[1] * v[2] - n[2] * v[1];
        w[1] = n[2] * v[0] - n[0] * v[2];
        w[2] = n[0] * v[1] - n[1] * v[0];
    } else {
        float inv;
        w[0] = -v[1];
        w[1] = v[0];
        w[2] = 0.0f;
        inv = 1.0f / sqrtf(w[0] * w[0] + w[1] * w[1] + w[2] * w[2]);
        w[0] = inv * w[0];
        w[1] = inv * w[1];
        w[2] = inv * w[2];
        n[0] = v[1] * w[2] - v[2] * w[1];
        n[1] = v[2] * w[0] - v[0] * w[2];
        n[2] = v[0] * w[1] - v[1] * w[0];
    }
    out1[0] = w[0];
    out1[1] = w[1];
    out1[2] = w[2];
    out2[0] = n[0];
    out2[1] = n[1];
    out2[2] = n[2];
}
