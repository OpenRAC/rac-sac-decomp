/* func_00131468 -- 440 bytes.
 *
 * A function of the boot executable at 0x00131468; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms eight complex samples in place. It combines the even and the odd
 * samples in two steps and rotates two of the odd results by one eighth of a
 * turn with the weight at index 1. The results stay in bit-reversed order.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB91C0.c.
 */

void func_00131468(float *samples, const float *weights)
{
    float weight;
    float sum_ar, sum_ai, sum_br, sum_bi;
    float dif_ar, dif_ai, dif_br, dif_bi;
    float out0_r, out0_i, out1_r, out1_i, out2_r, out2_i, out3_r, out3_i;
    float out4_r, out4_i, out5_r, out5_i, out6_r, out6_i, out7_r, out7_i;

    weight = weights[1];

    /* even samples */
    sum_ar = samples[0] + samples[8];
    sum_ai = samples[1] + samples[9];
    dif_ar = samples[0] - samples[8];
    dif_ai = samples[1] - samples[9];
    sum_br = samples[4] + samples[12];
    sum_bi = samples[5] + samples[13];
    dif_br = samples[4] - samples[12];
    dif_bi = samples[5] - samples[13];
    out0_r = sum_ar + sum_br;
    out0_i = sum_ai + sum_bi;
    out2_r = sum_ar - sum_br;
    out2_i = sum_ai - sum_bi;
    out1_r = dif_ar - dif_bi;
    out1_i = dif_ai + dif_br;
    out3_r = dif_ar + dif_bi;
    out3_i = dif_ai - dif_br;

    /* odd samples */
    sum_ar = samples[2] + samples[10];
    sum_ai = samples[3] + samples[11];
    dif_ar = samples[2] - samples[10];
    dif_ai = samples[3] - samples[11];
    sum_br = samples[6] + samples[14];
    sum_bi = samples[7] + samples[15];
    dif_br = samples[6] - samples[14];
    dif_bi = samples[7] - samples[15];
    out4_r = sum_ar + sum_br;
    out4_i = sum_ai + sum_bi;
    out6_r = sum_ar - sum_br;
    out6_i = sum_ai - sum_bi;
    sum_ar = dif_ar - dif_bi;
    sum_ai = dif_ai + dif_br;
    sum_br = dif_ar + dif_bi;
    sum_bi = dif_ai - dif_br;
    out5_r = weight * (sum_ar - sum_ai);
    out5_i = weight * (sum_ar + sum_ai);
    out7_r = weight * (sum_br - sum_bi);
    out7_i = weight * (sum_br + sum_bi);

    samples[8] = out1_r + out5_r;
    samples[9] = out1_i + out5_i;
    samples[10] = out1_r - out5_r;
    samples[11] = out1_i - out5_i;
    samples[12] = out3_r - out7_i;
    samples[13] = out3_i + out7_r;
    samples[14] = out3_r + out7_i;
    samples[15] = out3_i - out7_r;
    samples[0] = out0_r + out4_r;
    samples[1] = out0_i + out4_i;
    samples[2] = out0_r - out4_r;
    samples[3] = out0_i - out4_i;
    samples[4] = out2_r - out6_i;
    samples[5] = out2_i + out6_r;
    samples[6] = out2_r + out6_i;
    samples[7] = out2_i - out6_r;
}
