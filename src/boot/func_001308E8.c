/* func_001308E8 -- 1248 bytes.
 *
 * A function of the boot executable at 0x001308E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms sixteen complex samples in place. It combines four groups of four
 * samples, rotates the results with weights computed from the entries 1 and 2
 * of the table and combines them again. The results stay in bit-reversed
 * order.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB8640.c.
 */

void func_001308E8(float *samples, const float *weights)
{
    float diagonal, weight_r, weight_i;
    float a_r, a_i, b_r, b_i, c_r, c_i, d_r, d_i;
    float t0_r, t0_i, t1_r, t1_i, t2_r, t2_i, t3_r, t3_i;
    float t4_r, t4_i, t5_r, t5_i, t6_r, t6_i, t7_r, t7_i;
    float t8_r, t8_i, t9_r, t9_i, t10_r, t10_i, t11_r, t11_i;
    float t12_r, t12_i, t13_r, t13_i, t14_r, t14_i, t15_r, t15_i;

    diagonal = weights[1];
    weight_i = diagonal * weights[2];
    weight_r = weight_i + weights[2];

    a_r = samples[0] + samples[16];
    a_i = samples[1] + samples[17];
    b_r = samples[0] - samples[16];
    b_i = samples[1] - samples[17];
    c_r = samples[8] + samples[24];
    c_i = samples[9] + samples[25];
    d_r = samples[8] - samples[24];
    d_i = samples[9] - samples[25];
    t0_r = a_r + c_r;
    t0_i = a_i + c_i;
    t4_r = a_r - c_r;
    t4_i = a_i - c_i;
    t8_r = b_r - d_i;
    t8_i = b_i + d_r;
    t12_r = b_r + d_i;
    t12_i = b_i - d_r;

    a_r = samples[2] + samples[18];
    a_i = samples[3] + samples[19];
    b_r = samples[2] - samples[18];
    b_i = samples[3] - samples[19];
    c_r = samples[10] + samples[26];
    c_i = samples[11] + samples[27];
    d_r = samples[10] - samples[26];
    d_i = samples[11] - samples[27];
    t1_r = a_r + c_r;
    t1_i = a_i + c_i;
    t5_r = a_r - c_r;
    t5_i = a_i - c_i;
    a_r = b_r - d_i;
    a_i = b_i + d_r;
    t9_r = weight_r * a_r - weight_i * a_i;
    t9_i = weight_r * a_i + weight_i * a_r;
    a_r = b_r + d_i;
    a_i = b_i - d_r;
    t13_r = weight_i * a_r - weight_r * a_i;
    t13_i = weight_i * a_i + weight_r * a_r;

    a_r = samples[4] + samples[20];
    a_i = samples[5] + samples[21];
    b_r = samples[4] - samples[20];
    b_i = samples[5] - samples[21];
    c_r = samples[12] + samples[28];
    c_i = samples[13] + samples[29];
    d_r = samples[12] - samples[28];
    d_i = samples[13] - samples[29];
    t2_r = a_r + c_r;
    t2_i = a_i + c_i;
    t6_r = a_r - c_r;
    t6_i = a_i - c_i;
    a_r = b_r - d_i;
    a_i = b_i + d_r;
    t10_r = diagonal * (a_r - a_i);
    t10_i = diagonal * (a_i + a_r);
    a_r = b_r + d_i;
    a_i = b_i - d_r;
    t14_r = diagonal * (a_r + a_i);
    t14_i = diagonal * (a_i - a_r);

    a_r = samples[6] + samples[22];
    a_i = samples[7] + samples[23];
    b_r = samples[6] - samples[22];
    b_i = samples[7] - samples[23];
    c_r = samples[14] + samples[30];
    c_i = samples[15] + samples[31];
    d_r = samples[14] - samples[30];
    d_i = samples[15] - samples[31];
    t3_r = a_r + c_r;
    t3_i = a_i + c_i;
    t7_r = a_r - c_r;
    t7_i = a_i - c_i;
    a_r = b_r - d_i;
    a_i = b_i + d_r;
    t11_r = weight_i * a_r - weight_r * a_i;
    t11_i = weight_i * a_i + weight_r * a_r;
    a_r = b_r + d_i;
    a_i = b_i - d_r;
    t15_r = weight_r * a_r - weight_i * a_i;
    t15_i = weight_r * a_i + weight_i * a_r;

    a_r = t12_r - t14_r;
    a_i = t12_i - t14_i;
    b_r = t12_r + t14_r;
    b_i = t12_i + t14_i;
    c_r = t13_r - t15_r;
    c_i = t13_i - t15_i;
    d_r = t13_r + t15_r;
    d_i = t13_i + t15_i;
    samples[24] = a_r + c_r;
    samples[25] = a_i + c_i;
    samples[26] = a_r - c_r;
    samples[27] = a_i - c_i;
    samples[28] = b_r - d_i;
    samples[29] = b_i + d_r;
    samples[30] = b_r + d_i;
    samples[31] = b_i - d_r;

    a_r = t8_r + t10_r;
    a_i = t8_i + t10_i;
    b_r = t8_r - t10_r;
    b_i = t8_i - t10_i;
    c_r = t9_r + t11_r;
    c_i = t9_i + t11_i;
    d_r = t9_r - t11_r;
    d_i = t9_i - t11_i;
    samples[16] = a_r + c_r;
    samples[17] = a_i + c_i;
    samples[18] = a_r - c_r;
    samples[19] = a_i - c_i;
    samples[20] = b_r - d_i;
    samples[21] = b_i + d_r;
    samples[22] = b_r + d_i;
    samples[23] = b_i - d_r;

    a_r = t5_r - t7_i;
    a_i = t5_i + t7_r;
    c_r = diagonal * (a_r - a_i);
    c_i = diagonal * (a_i + a_r);
    a_r = t5_r + t7_i;
    a_i = t5_i - t7_r;
    d_r = diagonal * (a_r - a_i);
    d_i = diagonal * (a_i + a_r);
    a_r = t4_r - t6_i;
    a_i = t4_i + t6_r;
    b_r = t4_r + t6_i;
    b_i = t4_i - t6_r;
    samples[8] = a_r + c_r;
    samples[9] = a_i + c_i;
    samples[10] = a_r - c_r;
    samples[11] = a_i - c_i;
    samples[12] = b_r - d_i;
    samples[13] = b_i + d_r;
    samples[14] = b_r + d_i;
    samples[15] = b_i - d_r;

    a_r = t0_r + t2_r;
    a_i = t0_i + t2_i;
    b_r = t0_r - t2_r;
    b_i = t0_i - t2_i;
    c_r = t1_r + t3_r;
    c_i = t1_i + t3_i;
    d_r = t1_r - t3_r;
    d_i = t1_i - t3_i;
    samples[0] = a_r + c_r;
    samples[1] = a_i + c_i;
    samples[2] = a_r - c_r;
    samples[3] = a_i - c_i;
    samples[4] = b_r - d_i;
    samples[5] = b_i + d_r;
    samples[6] = b_r + d_i;
    samples[7] = b_i - d_r;
}
