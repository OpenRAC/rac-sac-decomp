/* func_0010C828 -- 300 bytes.
 *
 * A function of the boot executable at 0x0010C828; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a vector by the inverse of the 3 by 3 part of a 4 by 4 matrix,
 * formed from the nine cofactors and the determinant, without a test for a zero
 * determinant. The last argument is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_126B10.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

void func_0010C828(Vec3 *out, const float m[4][4], const Vec3 *in, int unused)
{
    float m00 = m[0][0];
    float m01 = m[0][1];
    float m02 = m[0][2];
    float m10 = m[1][0];
    float m11 = m[1][1];
    float m12 = m[1][2];
    float m20 = m[2][0];
    float m21 = m[2][1];
    float m22 = m[2][2];
    float xx = m22 * m11 - m12 * m21;
    float xy = m12 * m20 - m22 * m10;
    float xz = m10 * m21 - m20 * m11;
    float yx = m02 * m21 - m22 * m01;
    float yy = m22 * m00 - m02 * m20;
    float yz = m20 * m01 - m00 * m21;
    float zx = m12 * m01 - m02 * m11;
    float zy = m02 * m10 - m12 * m00;
    float zz = m00 * m11 - m10 * m01;
    float scale = 1.0f / (m00 * xx + m10 * yx + m20 * zx);
    float x = (in->x * xx + in->y * xy + in->z * xz) * scale;
    float y = (in->x * yx + in->y * yy + in->z * yz) * scale;
    float z = (in->x * zx + in->y * zy + in->z * zz) * scale;

    out->x = x;
    out->z = z;
    out->y = y;
}
