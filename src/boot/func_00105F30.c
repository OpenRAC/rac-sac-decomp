/* func_00105F30 : boot SCUS_976.23 @ 0x00105F30, 184 bytes.
 * Rotation matrix of a unit quaternion, stored in a contiguous 3x3 matrix.
 * The retail keeps the twelve products in named temporaries: that is what
 * fixes the order of the multiplications. */
typedef struct {
    float m[3][3];
} Mat3x3;

void func_00105F30(Mat3x3 *out, float *q)
{
    float x = q[0], y = q[1], z = q[2], w = q[3];
    float xx = x * x, yy = y * y, zz = z * z;
    float xy = x * y, xz = x * z, yz = y * z;
    float xw = x * w, yw = y * w, zw = z * w;
    out->m[0][0] = 1.0f - 2.0f * (yy + zz);
    out->m[0][1] = 2.0f * (xy + zw);
    out->m[0][2] = 2.0f * (xz - yw);
    out->m[1][0] = 2.0f * (xy - zw);
    out->m[1][1] = 1.0f - 2.0f * (xx + zz);
    out->m[1][2] = 2.0f * (yz + xw);
    out->m[2][0] = 2.0f * (xz + yw);
    out->m[2][1] = 2.0f * (yz - xw);
    out->m[2][2] = 1.0f - 2.0f * (xx + yy);
}
