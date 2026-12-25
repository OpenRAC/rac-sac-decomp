/* func_0010D320 -- 348 bytes.
 *
 * A function of the boot executable at 0x0010D320; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a point into the space of a matrix with three axis rows and an origin
 * row, three floats each: it subtracts the origin and multiplies the difference by
 * the inverse of the 3 by 3 part, formed from the nine cofactors and the
 * determinant without a test for zero. The difference is also stored in a local
 * vector that is not read back. The last argument is not read.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_126B10.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void func_0010D320(VEC3 *out, const float m[4][3], const VEC3 *in, int unused)
{
    VEC3 d;
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    float xx, xy, xz, yx, yy, yz, zx, zy, zz;
    float scale, x, y, z;

    Sub(&d, in, (const VEC3 *)m[3]);
    m00 = m[0][0];
    m01 = m[0][1];
    m02 = m[0][2];
    m10 = m[1][0];
    m11 = m[1][1];
    m12 = m[1][2];
    m20 = m[2][0];
    m21 = m[2][1];
    m22 = m[2][2];
    xx = m22 * m11 - m12 * m21;
    xy = m12 * m20 - m22 * m10;
    xz = m10 * m21 - m20 * m11;
    yx = m02 * m21 - m22 * m01;
    yy = m22 * m00 - m02 * m20;
    yz = m20 * m01 - m00 * m21;
    zx = m12 * m01 - m02 * m11;
    zy = m02 * m10 - m12 * m00;
    zz = m00 * m11 - m10 * m01;
    scale = 1.0f / (m00 * xx + m10 * yx + m20 * zx);
    x = (d.x * xx + d.y * xy + d.z * xz) * scale;
    y = (d.x * yx + d.y * yy + d.z * yz) * scale;
    z = (d.x * zx + d.y * zy + d.z * zz) * scale;
    out->x = x;
    out->z = z;
    out->y = y;
}
