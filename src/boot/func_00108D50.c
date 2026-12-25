/* func_00108D50 -- 716 bytes.
 *
 * A function of the boot executable at 0x00108D50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a 4 by 4 matrix by a matrix of four rows of three elements and
 * keeps the fourth column of the first matrix. Every element is read before
 * the first one is written, so the output may be either input.
 */

void func_00108D50(float *out, float *a, float *b)
{
    float a0 = a[0];
    float a1 = a[1];
    float a2 = a[2];
    float a3 = a[3];
    float a4 = a[4];
    float a5 = a[5];
    float a6 = a[6];
    float a7 = a[7];
    float a8 = a[8];
    float a9 = a[9];
    float a10 = a[10];
    float a11 = a[11];
    float a12 = a[12];
    float a13 = a[13];
    float a14 = a[14];
    float a15 = a[15];
    float b0 = b[0];
    float b1 = b[1];
    float b2 = b[2];
    float b3 = b[3];
    float b4 = b[4];
    float b5 = b[5];
    float b6 = b[6];
    float b7 = b[7];
    float b8 = b[8];
    float b9 = b[9];
    float b10 = b[10];
    float b11 = b[11];

    out[0] = a0 * b0 + a1 * b3 + a2 * b6 + a3 * b9;
    out[1] = a0 * b1 + a1 * b4 + a2 * b7 + a3 * b10;
    out[2] = a0 * b2 + a1 * b5 + a2 * b8 + a3 * b11;
    out[3] = a3;
    out[4] = a4 * b0 + a5 * b3 + a6 * b6 + a7 * b9;
    out[5] = a4 * b1 + a5 * b4 + a6 * b7 + a7 * b10;
    out[6] = a4 * b2 + a5 * b5 + a6 * b8 + a7 * b11;
    out[7] = a7;
    out[8] = a8 * b0 + a9 * b3 + a10 * b6 + a11 * b9;
    out[9] = a8 * b1 + a9 * b4 + a10 * b7 + a11 * b10;
    out[10] = a8 * b2 + a9 * b5 + a10 * b8 + a11 * b11;
    out[11] = a11;
    out[12] = a12 * b0 + a13 * b3 + a14 * b6 + a15 * b9;
    out[13] = a12 * b1 + a13 * b4 + a14 * b7 + a15 * b10;
    out[14] = a12 * b2 + a13 * b5 + a14 * b8 + a15 * b11;
    out[15] = a15;
}
