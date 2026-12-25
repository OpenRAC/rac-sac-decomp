/* func_0010B040 -- 216 bytes.
 *
 * A function of the boot executable at 0x0010B040; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the inverse of the 3 by 3 part of a matrix whose axes are perpendicular
 * but may have different lengths: the transposed values, each axis divided by
 * its squared length. The matrices hold three floats per row. The third argument
 * is not read.
 */

void func_0010B040(float *out, float *m, int unused)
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
    float s0 = 1.0f / (m00 * m00 + m01 * m01 + m02 * m02);
    float s1 = 1.0f / (m10 * m10 + m11 * m11 + m12 * m12);
    float s2 = 1.0f / (m20 * m20 + m21 * m21 + m22 * m22);

    out[0] = m00 * s0;
    out[1] = m10 * s1;
    out[2] = m20 * s2;
    out[3] = m01 * s0;
    out[4] = m11 * s1;
    out[5] = m21 * s2;
    out[6] = m02 * s0;
    out[7] = m12 * s1;
    out[8] = m22 * s2;
}
