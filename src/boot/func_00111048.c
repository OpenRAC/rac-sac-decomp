/* func_00111048 -- 160 bytes.
 *
 * A function of the boot executable at 0x00111048; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies each of the first three rows of a matrix with rows of four floats
 * by its own factor and copies the translation row unchanged. The fourth
 * column of the output is set to 0, 0, 0 and 1. All inputs are read before the
 * first write, so input and output may be the same matrix. The second argument
 * is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128E28.c.
 */

void func_00111048(float *out, int unused, float *in, float s0, float s1, float s2)
{
    float v0 = s0 * in[0];
    float v1 = s0 * in[1];
    float v2 = s0 * in[2];
    float v3 = s1 * in[4];
    float v4 = s1 * in[5];
    float v5 = s1 * in[6];
    float v6 = s2 * in[8];
    float v7 = s2 * in[9];
    float v8 = s2 * in[10];
    float v9 = in[12];
    float v10 = in[13];
    float v11 = in[14];

    out[0] = v0;
    out[15] = 1.0f;
    out[1] = v1;
    out[2] = v2;
    out[4] = v3;
    out[5] = v4;
    out[6] = v5;
    out[8] = v6;
    out[9] = v7;
    out[10] = v8;
    out[12] = v9;
    out[13] = v10;
    out[14] = v11;
    out[7] = 0.0f;
    out[11] = 0.0f;
    out[3] = 0.0f;
}
