/* func_00105440 -- 200 bytes.
 *
 * A function of the boot executable at 0x00105440; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a quaternion to a rotation matrix. Writes the three axis rows of a
 * 4 by 4 matrix, with zero in their fourth column, and leaves the last row
 * alone.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_122F50.c.
 */

void func_00105440(float *m, float *q)
{
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float xx = x * x;
    float yy = y * y;
    float zz = z * z;
    float xy = x * y;
    float xz = x * z;
    float xw = x * w;
    float yz = y * z;
    float yw = y * w;
    float zw = z * w;
    float n = 0.0f;

    m[0] = 1.0f - 2.0f * (yy + zz);
    m[1] = 2.0f * (xy + zw);
    m[2] = 2.0f * (xz - yw);
    m[11] = n;
    m[4] = 2.0f * (xy - zw);
    m[5] = 1.0f - 2.0f * (xx + zz);
    m[6] = 2.0f * (yz + xw);
    m[7] = n;
    m[8] = 2.0f * (xz + yw);
    m[9] = 2.0f * (yz - xw);
    m[10] = 1.0f - 2.0f * (xx + yy);
    m[3] = n;
}
