/* func_0010D058 -- 296 bytes.
 *
 * A function of the boot executable at 0x0010D058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a point into the space of a 4 by 4 matrix with three perpendicular axes
 * and an origin: it subtracts the origin and divides the dot product with each
 * axis by the squared length of that axis. The last argument is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_126F70.c.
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

void func_0010D058(float *out, float *m, float *b, int unused)
{
    float d[3];
    float x;
    float y;
    float z;

    Sub3(d, b, m + 12);
    x = Dot3(d, m) * (1.0f / Dot3(m, m));
    y = Dot3(d, m + 4) * (1.0f / Dot3(m + 4, m + 4));
    z = Dot3(d, m + 8) * (1.0f / Dot3(m + 8, m + 8));
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
