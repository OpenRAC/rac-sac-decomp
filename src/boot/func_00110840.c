/* func_00110840 -- 196 bytes.
 *
 * A function of the boot executable at 0x00110840; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a 4x4 matrix and moves its translation by an offset given in the axes
 * of the matrix. The fourth column of the output is set to 0, 0, 0 and 1. The
 * integer argument between output and input is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128A88.c.
 */

void func_00110840(float x, float y, float z, float *out,
                 int unused, const float *matrix)
{
    float m0 = matrix[0];
    float m1 = matrix[1];
    float m2 = matrix[2];
    float m4 = matrix[4];
    float m5 = matrix[5];
    float m6 = matrix[6];
    float m8 = matrix[8];
    float m9 = matrix[9];
    float m10 = matrix[10];
    float m12 = matrix[12];
    float m13 = matrix[13];
    float m14 = matrix[14];
    float t0 = x * m0 + y * m4 + z * m8 + m12;
    float t1 = x * m1 + y * m5 + z * m9 + m13;
    float t2 = x * m2 + y * m6 + z * m10 + m14;
    out[15] = 1.0f;
    out[0] = m0;
    out[1] = m1;
    out[2] = m2;
    out[4] = m4;
    out[5] = m5;
    out[6] = m6;
    out[8] = m8;
    out[9] = m9;
    out[10] = m10;
    out[12] = t0;
    out[13] = t1;
    out[14] = t2;
    out[7] = 0.0f;
    out[11] = 0.0f;
    out[3] = 0.0f;
}
