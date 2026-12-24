/* func_0010D180 -- 232 bytes.
 *
 * A function of the boot executable at 0x0010D180; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a point into the space of a 4 by 4 matrix with perpendicular axes of
 * one length: subtracts the origin row and divides the dot product with each
 * axis row by the squared length of the first axis. The fourth argument is not
 * read; the level function with the same instructions declares it as a hint
 * about the matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_126DC8.c.
 */

static inline void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static inline float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void func_0010D180(float *out, float *m, float *b, int unused)
{
    float d[3];
    float x;
    float y;
    float z;
    float inv;

    Sub3(d, b, m + 12);
    inv = 1.0f / Dot3(m, m);
    x = Dot3(d, m) * inv;
    y = Dot3(d, m + 4) * inv;
    z = Dot3(d, m + 8) * inv;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
