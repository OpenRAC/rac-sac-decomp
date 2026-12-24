/* func_00109020 -- 812 bytes.
 *
 * A function of the boot executable at 0x00109020; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies two affine matrices, a by b. The first is packed in 12 floats,
 * three axis rows and an origin row. The second is a 4 by 4 matrix. Writes the
 * product as a 4 by 4 matrix.
 */

void func_00109020(float *out, float *a, float *b)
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
    float b12 = b[12];
    float b13 = b[13];
    float b14 = b[14];
    float b15 = b[15];

    out[0] = a0 * b0 + a1 * b4 + a2 * b8;
    out[1] = a0 * b1 + a1 * b5 + a2 * b9;
    out[2] = a0 * b2 + a1 * b6 + a2 * b10;
    out[3] = a0 * b3 + a1 * b7 + a2 * b11;
    out[4] = a3 * b0 + a4 * b4 + a5 * b8;
    out[5] = a3 * b1 + a4 * b5 + a5 * b9;
    out[6] = a3 * b2 + a4 * b6 + a5 * b10;
    out[7] = a3 * b3 + a4 * b7 + a5 * b11;
    out[8] = a6 * b0 + a7 * b4 + a8 * b8;
    out[9] = a6 * b1 + a7 * b5 + a8 * b9;
    out[10] = a6 * b2 + a7 * b6 + a8 * b10;
    out[11] = a6 * b3 + a7 * b7 + a8 * b11;
    out[12] = a9 * b0 + a10 * b4 + a11 * b8 + b12;
    out[13] = a9 * b1 + a10 * b5 + a11 * b9 + b13;
    out[14] = a9 * b2 + a10 * b6 + a11 * b10 + b14;
    out[15] = a9 * b3 + a10 * b7 + a11 * b11 + b15;
}
