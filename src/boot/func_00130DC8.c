/* func_00130DC8 -- 1696 bytes.
 *
 * A function of the boot executable at 0x00130DC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms sixteen complex samples in place after an extra rotation of the
 * inputs. It uses seven weights of the table (indexes 1 and 4 to 9) and leaves
 * the results in bit-reversed order.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB8B20.c.
 */

void func_00130DC8(float *samples, const float *weights)
{
    float diagonal, w1_r, w1_i, w2_r, w2_i, w3_r, w3_i;
    float a_r, a_i, b_r, b_i, c_r, c_i;
    float t0_r, t0_i, t1_r, t1_i, t2_r, t2_i, t3_r, t3_i;
    float t4_r, t4_i, t5_r, t5_i, t6_r, t6_i, t7_r, t7_i;
    float t8_r, t8_i, t9_r, t9_i, t10_r, t10_i, t11_r, t11_i;
    float t12_r, t12_i, t13_r, t13_i, t14_r, t14_i, t15_r, t15_i;

    diagonal = weights[1];
    w1_r = weights[4];
    w1_i = weights[5];
    w3_r = weights[6];
    w3_i = weights[7];
    w2_r = weights[8];
    w2_i = weights[9];

    b_r = samples[0] - samples[17];
    b_i = samples[1] + samples[16];
    a_r = samples[8] - samples[25];
    a_i = samples[9] + samples[24];
    c_r = diagonal * (a_r - a_i);
    c_i = diagonal * (a_i + a_r);
    t0_r = b_r + c_r;
    t0_i = b_i + c_i;
    t4_r = b_r - c_r;
    t4_i = b_i - c_i;
    b_r = samples[0] + samples[17];
    b_i = samples[1] - samples[16];
    a_r = samples[8] + samples[25];
    a_i = samples[9] - samples[24];
    c_r = diagonal * (a_r - a_i);
    c_i = diagonal * (a_i + a_r);
    t8_r = b_r - c_i;
    t8_i = b_i + c_r;
    t12_r = b_r + c_i;
    t12_i = b_i - c_r;

    a_r = samples[2] - samples[19];
    a_i = samples[3] + samples[18];
    b_r = w1_r * a_r - w1_i * a_i;
    b_i = w1_r * a_i + w1_i * a_r;
    a_r = samples[10] - samples[27];
    a_i = samples[11] + samples[26];
    c_r = w3_i * a_r - w3_r * a_i;
    c_i = w3_i * a_i + w3_r * a_r;
    t1_r = b_r + c_r;
    t1_i = b_i + c_i;
    t5_r = b_r - c_r;
    t5_i = b_i - c_i;
    a_r = samples[2] + samples[19];
    a_i = samples[3] - samples[18];
    b_r = w3_r * a_r - w3_i * a_i;
    b_i = w3_r * a_i + w3_i * a_r;
    a_r = samples[10] + samples[27];
    a_i = samples[11] - samples[26];
    c_r = w1_r * a_r + w1_i * a_i;
    c_i = w1_r * a_i - w1_i * a_r;
    t9_r = b_r - c_r;
    t9_i = b_i - c_i;
    t13_r = b_r + c_r;
    t13_i = b_i + c_i;

    a_r = samples[4] - samples[21];
    a_i = samples[5] + samples[20];
    b_r = w2_r * a_r - w2_i * a_i;
    b_i = w2_r * a_i + w2_i * a_r;
    a_r = samples[12] - samples[29];
    a_i = samples[13] + samples[28];
    c_r = w2_i * a_r - w2_r * a_i;
    c_i = w2_i * a_i + w2_r * a_r;
    t2_r = b_r + c_r;
    t2_i = b_i + c_i;
    t6_r = b_r - c_r;
    t6_i = b_i - c_i;
    a_r = samples[4] + samples[21];
    a_i = samples[5] - samples[20];
    b_r = w2_i * a_r - w2_r * a_i;
    b_i = w2_i * a_i + w2_r * a_r;
    a_r = samples[12] + samples[29];
    a_i = samples[13] - samples[28];
    c_r = w2_r * a_r - w2_i * a_i;
    c_i = w2_r * a_i + w2_i * a_r;
    t10_r = b_r - c_r;
    t10_i = b_i - c_i;
    t14_r = b_r + c_r;
    t14_i = b_i + c_i;

    a_r = samples[6] - samples[23];
    a_i = samples[7] + samples[22];
    b_r = w3_r * a_r - w3_i * a_i;
    b_i = w3_r * a_i + w3_i * a_r;
    a_r = samples[14] - samples[31];
    a_i = samples[15] + samples[30];
    c_r = w1_i * a_r - w1_r * a_i;
    c_i = w1_i * a_i + w1_r * a_r;
    t3_r = b_r + c_r;
    t3_i = b_i + c_i;
    t7_r = b_r - c_r;
    t7_i = b_i - c_i;
    a_r = samples[6] + samples[23];
    a_i = samples[7] - samples[22];
    b_r = w1_i * a_r + w1_r * a_i;
    b_i = w1_i * a_i - w1_r * a_r;
    a_r = samples[14] + samples[31];
    a_i = samples[15] - samples[30];
    c_r = w3_i * a_r - w3_r * a_i;
    c_i = w3_i * a_i + w3_r * a_r;
    t11_r = b_r + c_r;
    t11_i = b_i + c_i;
    t15_r = b_r - c_r;
    t15_i = b_i - c_i;

    b_r = t0_r + t2_r;
    b_i = t0_i + t2_i;
    c_r = t1_r + t3_r;
    c_i = t1_i + t3_i;
    samples[0] = b_r + c_r;
    samples[1] = b_i + c_i;
    samples[2] = b_r - c_r;
    samples[3] = b_i - c_i;
    b_r = t0_r - t2_r;
    b_i = t0_i - t2_i;
    c_r = t1_r - t3_r;
    c_i = t1_i - t3_i;
    samples[4] = b_r - c_i;
    samples[5] = b_i + c_r;
    samples[6] = b_r + c_i;
    samples[7] = b_i - c_r;

    b_r = t4_r - t6_i;
    b_i = t4_i + t6_r;
    a_r = t5_r - t7_i;
    a_i = t5_i + t7_r;
    c_r = diagonal * (a_r - a_i);
    c_i = diagonal * (a_i + a_r);
    samples[8] = b_r + c_r;
    samples[9] = b_i + c_i;
    samples[10] = b_r - c_r;
    samples[11] = b_i - c_i;
    b_r = t4_r + t6_i;
    b_i = t4_i - t6_r;
    a_r = t5_r + t7_i;
    a_i = t5_i - t7_r;
    c_r = diagonal * (a_r - a_i);
    c_i = diagonal * (a_i + a_r);
    samples[12] = b_r - c_i;
    samples[13] = b_i + c_r;
    samples[14] = b_r + c_i;
    samples[15] = b_i - c_r;

    b_r = t8_r + t10_r;
    b_i = t8_i + t10_i;
    c_r = t9_r - t11_r;
    c_i = t9_i - t11_i;
    samples[16] = b_r + c_r;
    samples[17] = b_i + c_i;
    samples[18] = b_r - c_r;
    samples[19] = b_i - c_i;
    b_r = t8_r - t10_r;
    b_i = t8_i - t10_i;
    c_r = t9_r + t11_r;
    c_i = t9_i + t11_i;
    samples[20] = b_r - c_i;
    samples[21] = b_i + c_r;
    samples[22] = b_r + c_i;
    samples[23] = b_i - c_r;

    b_r = t12_r - t14_i;
    b_i = t12_i + t14_r;
    a_r = t13_r + t15_i;
    a_i = t13_i - t15_r;
    c_r = diagonal * (a_r - a_i);
    c_i = diagonal * (a_i + a_r);
    samples[24] = b_r + c_r;
    samples[25] = b_i + c_i;
    samples[26] = b_r - c_r;
    samples[27] = b_i - c_i;
    b_r = t12_r + t14_i;
    b_i = t12_i - t14_r;
    a_r = t13_r - t15_i;
    a_i = t13_i + t15_r;
    c_r = diagonal * (a_r - a_i);
    c_i = diagonal * (a_i + a_r);
    samples[28] = b_r - c_i;
    samples[29] = b_i + c_r;
    samples[30] = b_r + c_i;
    samples[31] = b_i - c_r;
}
