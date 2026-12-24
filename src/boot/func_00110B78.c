/* func_00110B78 -- 112 bytes.
 *
 * A function of the boot executable at 0x00110B78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the nine floats of a 3 by 3 matrix by three factors, one for each
 * position inside a row, and writes the result to another matrix, which may be
 * the same one. The third argument is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_03_126E70.c.
 */

void func_00110B78(float *a0, float *a1, int unused, float m0, float m1, float m2)
{
    float v0 = a1[0] * m0;
    float v1 = a1[1] * m1;
    float v2 = a1[2] * m2;
    float v3 = a1[3] * m0;
    float v4 = a1[4] * m1;
    float v5 = a1[5] * m2;
    float v6 = a1[6] * m0;
    float v7 = a1[7] * m1;
    float v8 = a1[8] * m2;
    a0[0] = v0;
    a0[1] = v1;
    a0[2] = v2;
    a0[3] = v3;
    a0[4] = v4;
    a0[5] = v5;
    a0[6] = v6;
    a0[7] = v7;
    a0[8] = v8;
}
