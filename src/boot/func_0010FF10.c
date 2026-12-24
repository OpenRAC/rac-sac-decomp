/* func_0010FF10 -- 348 bytes.
 *
 * A function of the boot executable at 0x0010FF10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the upper 3 by 3 parts of two 4 by 4 matrices, a by b. Writes the
 * product as 9 packed floats.
 */

void func_0010FF10(float *out, float *a, float *b)
{
    float a0 = a[0];
    float a1 = a[1];
    float a2 = a[2];
    float a3 = a[4];
    float a4 = a[5];
    float a5 = a[6];
    float a6 = a[8];
    float a7 = a[9];
    float a8 = a[10];
    float b0 = b[0];
    float b1 = b[1];
    float b2 = b[2];
    float b3 = b[4];
    float b4 = b[5];
    float b5 = b[6];
    float b6 = b[8];
    float b7 = b[9];
    float b8 = b[10];

    out[0] = a0 * b0 + a1 * b3 + a2 * b6;
    out[1] = a0 * b1 + a1 * b4 + a2 * b7;
    out[2] = a0 * b2 + a1 * b5 + a2 * b8;
    out[3] = a3 * b0 + a4 * b3 + a5 * b6;
    out[4] = a3 * b1 + a4 * b4 + a5 * b7;
    out[5] = a3 * b2 + a4 * b5 + a5 * b8;
    out[6] = a6 * b0 + a7 * b3 + a8 * b6;
    out[7] = a6 * b1 + a7 * b4 + a8 * b7;
    out[8] = a6 * b2 + a7 * b5 + a8 * b8;
}
