/* func_0010CB08 -- 132 bytes.
 *
 * A function of the boot executable at 0x0010CB08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a vector by the upper 3 by 3 part of a 4 by 4 matrix, without
 * translation.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_126D38.c.
 */

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void func_0010CB08(float *out, float *m, float *v)
{
    float x = Dot3(v, m);
    float y = Dot3(v, m + 4);
    float z = Dot3(v, m + 8);

    out[0] = x;
    out[1] = y;
    out[2] = z;
}
