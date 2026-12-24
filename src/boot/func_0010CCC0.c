/* func_0010CCC0 -- 248 bytes.
 *
 * A function of the boot executable at 0x0010CCC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a vector by the inverse of a 3 by 3 matrix whose axes are
 * perpendicular: each result is the dot product with one axis divided by the
 * squared length of that axis. The fourth argument is not read; the level
 * function with the same instructions declares it as a hint about the matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_126C40.c.
 */

void func_0010CCC0(float *out, float *m, float *v, int unused)
{
    float *c0 = m;
    float *c1 = m + 3;
    float *c2 = m + 6;
    float inv0 = 1.0f / (c0[0] * c0[0] + c0[1] * c0[1] + c0[2] * c0[2]);
    float inv1 = 1.0f / (c1[0] * c1[0] + c1[1] * c1[1] + c1[2] * c1[2]);
    float inv2 = 1.0f / (c2[0] * c2[0] + c2[1] * c2[1] + c2[2] * c2[2]);
    float r0 = (v[0] * c0[0] + v[1] * c0[1] + v[2] * c0[2]) * inv0;
    float r1 = (v[0] * c1[0] + v[1] * c1[1] + v[2] * c1[2]) * inv1;
    float r2 = (v[0] * c2[0] + v[1] * c2[1] + v[2] * c2[2]) * inv2;
    out[0] = r0;
    out[1] = r1;
    out[2] = r2;
}
