/* func_0010D5A8 -- 232 bytes.
 *
 * A function of the boot executable at 0x0010D5A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a point into the space of a matrix packed in 12 floats, with
 * perpendicular axes of one length: subtracts the origin row and divides the
 * dot product with each axis row by the squared length of the first axis. The
 * fourth argument is not read; the level function with the same instructions
 * declares it as a hint about the matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0EB828.c.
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

void func_0010D5A8(float *out, float *m, float *b, int unused)
{
    float d[3];
    float s;
    float x;
    float y;
    float z;

    Sub3(d, b, m + 9);
    s = 1.0f / Dot3(m, m);
    x = Dot3(d, m);
    y = Dot3(d, m + 3);
    z = Dot3(d, m + 6);
    out[0] = x * s;
    out[1] = y * s;
    out[2] = z * s;
}
