/* func_001086E8 -- 348 bytes.
 *
 * A function of the boot executable at 0x001086E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the upper left 3 by 3 parts of two matrices with four columns
 * and writes the product in the same form.
 */

void func_001086E8(float *out, float *a, float *b)
{
    float t0, t1, t2, t3, t4, t5, t6, t7, t8;

    t0 = a[0] * b[0] + a[1] * b[4] + a[2] * b[8];
    t1 = a[0] * b[1] + a[1] * b[5] + a[2] * b[9];
    t2 = a[0] * b[2] + a[1] * b[6] + a[2] * b[10];
    t3 = a[4] * b[0] + a[5] * b[4] + a[6] * b[8];
    t4 = a[4] * b[1] + a[5] * b[5] + a[6] * b[9];
    t5 = a[4] * b[2] + a[5] * b[6] + a[6] * b[10];
    t6 = a[8] * b[0] + a[9] * b[4] + a[10] * b[8];
    t7 = a[8] * b[1] + a[9] * b[5] + a[10] * b[9];
    t8 = a[8] * b[2] + a[9] * b[6] + a[10] * b[10];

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
