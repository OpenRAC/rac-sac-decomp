/* func_001115C8 -- 408 bytes.
 *
 * A function of the boot executable at 0x001115C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the rotation matrix for a unit axis from the sine and cosine of an
 * angle and applies it to the three rows of a 3x3 matrix, writing the nine
 * results to the output. All inputs are read before the first store, so input
 * and output may be the same matrix. The integer argument after the two
 * matrices is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_129130.c.
 */

void func_001115C8(float *out, const float *in, int unused, float x, float y, float z, float s, float c)
{
    float m0 = in[0];
    float m1 = in[1];
    float m2 = in[2];
    float m3 = in[3];
    float m4 = in[4];
    float m5 = in[5];
    float m6 = in[6];
    float m7 = in[7];
    float m8 = in[8];
    float t = 1.0f - c;
    float tx = t * x;
    float ty = t * y;
    float tz = t * z;
    float sx = s * x;
    float xz = tx * z;
    float xy = tx * y;
    float sy = s * y;
    float sz = s * z;
    float xx = tx * x;
    float yz = ty * z;
    float yy = ty * y;
    float zz = tz * z;
    float r00 = xx + c;
    float r10 = xy + sz;
    float r20 = xz - sy;
    float r01 = xy - sz;
    float r11 = yy + c;
    float r21 = yz + sx;
    float r02 = xz + sy;
    float r12 = yz - sx;
    float r22 = zz + c;

    out[0] = m0 * r00 + m1 * r01 + m2 * r02;
    out[1] = m0 * r10 + m1 * r11 + m2 * r12;
    out[2] = m0 * r20 + m1 * r21 + m2 * r22;
    out[3] = m3 * r00 + m4 * r01 + m5 * r02;
    out[4] = m3 * r10 + m4 * r11 + m5 * r12;
    out[5] = m3 * r20 + m4 * r21 + m5 * r22;
    out[6] = m6 * r00 + m7 * r01 + m8 * r02;
    out[7] = m6 * r10 + m7 * r11 + m8 * r12;
    out[8] = m6 * r20 + m7 * r21 + m8 * r22;
}
