/* func_001082C8 -- 348 bytes.
 *
 * A function of the boot executable at 0x001082C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies two 3 by 3 matrices stored without padding and writes the
 * product as the upper left part of a matrix with four columns.
 */

void func_001082C8(float *out, float *a, float *b)
{
    float t0, t1, t2, t3, t4, t5, t6, t7, t8;

    t0 = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
    t1 = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
    t2 = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];
    t3 = a[3] * b[0] + a[4] * b[3] + a[5] * b[6];
    t4 = a[3] * b[1] + a[4] * b[4] + a[5] * b[7];
    t5 = a[3] * b[2] + a[4] * b[5] + a[5] * b[8];
    t6 = a[6] * b[0] + a[7] * b[3] + a[8] * b[6];
    t7 = a[6] * b[1] + a[7] * b[4] + a[8] * b[7];
    t8 = a[6] * b[2] + a[7] * b[5] + a[8] * b[8];

    out[0] = t0;
    out[1] = t1;
    out[2] = t2;
    out[4] = t3;
    out[5] = t4;
    out[6] = t5;
    out[8] = t6;
    out[9] = t7;
    out[10] = t8;
}
