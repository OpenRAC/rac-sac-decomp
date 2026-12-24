/* func_0010B118 -- 152 bytes.
 *
 * A function of the boot executable at 0x0010B118; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the inverse of a 3 by 3 matrix that holds a rotation with one uniform
 * scale: the transposed values times 1 divided by the squared length of the
 * first row.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_126628.c.
 */

void func_0010B118(float *out, float *m)
{
    float m00 = m[0];
    float m01 = m[1];
    float m02 = m[2];
    float m10 = m[3];
    float m11 = m[4];
    float m12 = m[5];
    float m20 = m[6];
    float m21 = m[7];
    float m22 = m[8];
    float s = 1.0f / (m00 * m00 + m01 * m01 + m02 * m02);

    out[0] = m00 * s;
    out[1] = m10 * s;
    out[2] = m20 * s;
    out[3] = m01 * s;
    out[4] = m11 * s;
    out[5] = m21 * s;
    out[6] = m02 * s;
    out[7] = m12 * s;
    out[8] = m22 * s;
}
