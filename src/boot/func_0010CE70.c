/* func_0010CE70 -- 132 bytes.
 *
 * A function of the boot executable at 0x0010CE70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a vector by the inverse of a 3 by 3 rotation matrix: each result
 * is the dot product with one axis row. The fourth argument is not read; the
 * level function with the same instructions declares it as a hint about the
 * matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_126D38.c.
 */

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void func_0010CE70(float *out, float *m, float *v, int unused)
{
    float r0 = Dot3(v, m);
    float r1 = Dot3(v, m + 3);
    float r2 = Dot3(v, m + 6);

    out[0] = r0;
    out[1] = r1;
    out[2] = r2;
}
