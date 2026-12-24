/* func_00130430 -- 1204 bytes.
 *
 * A function of the boot executable at 0x00130430; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs one pass of the second kind over a block of complex samples in place.
 * It works like the pass in func_001300B0 but combines the samples after an
 * extra quarter turn and reads the weights from both ends of the table.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB8188.c.
 */

void func_00130430(int count, float *samples, const float *weights)
{
    int low, high1, high2, high3;
    int at, half, step, column, mirror;
    float diagonal, w1_r, w1_i, w3_r, w3_i, m1_r, m1_i, m3_r, m3_i;
    float a_r, a_i, b_r, b_i, c_r, c_i, d_r, d_i;
    float p_r, p_i, q_r, q_i;

    half = count >> 3;
    step = 2 * half;
    diagonal = weights[1];
    high1 = step;
    high2 = high1 + step;
    high3 = high2 + step;
    a_r = samples[0] - samples[high2 + 1];
    a_i = samples[1] + samples[high2];
    b_r = samples[0] + samples[high2 + 1];
    b_i = samples[1] - samples[high2];
    c_r = samples[high1] - samples[high3 + 1];
    c_i = samples[high1 + 1] + samples[high3];
    d_r = samples[high1] + samples[high3 + 1];
    d_i = samples[high1 + 1] - samples[high3];
    p_r = diagonal * (c_r - c_i);
    p_i = diagonal * (c_i + c_r);
    samples[0] = a_r + p_r;
    samples[1] = a_i + p_i;
    samples[high1] = a_r - p_r;
    samples[high1 + 1] = a_i - p_i;
    p_r = diagonal * (d_r - d_i);
    p_i = diagonal * (d_i + d_r);
    samples[high2] = b_r - p_i;
    samples[high2 + 1] = b_i + p_r;
    samples[high3] = b_r + p_i;
    samples[high3 + 1] = b_i - p_r;

    column = 0;
    mirror = 2 * step;
    for (at = 2; at < half; at += 2) {
        column += 4;
        w1_r = weights[column];
        w1_i = weights[column + 1];
        w3_r = weights[column + 2];
        w3_i = -weights[column + 3];
        mirror -= 4;
        m1_i = weights[mirror];
        m1_r = weights[mirror + 1];
        m3_i = weights[mirror + 2];
        m3_r = -weights[mirror + 3];

        high1 = at + step;
        high2 = high1 + step;
        high3 = high2 + step;
        a_r = samples[at] - samples[high2 + 1];
        a_i = samples[at + 1] + samples[high2];
        b_r = samples[at] + samples[high2 + 1];
        b_i = samples[at + 1] - samples[high2];
        c_r = samples[high1] - samples[high3 + 1];
        c_i = samples[high1 + 1] + samples[high3];
        d_r = samples[high1] + samples[high3 + 1];
        d_i = samples[high1 + 1] - samples[high3];
        p_r = w1_r * a_r - w1_i * a_i;
        p_i = w1_r * a_i + w1_i * a_r;
        q_r = m1_r * c_r - m1_i * c_i;
        q_i = m1_r * c_i + m1_i * c_r;
        samples[at] = p_r + q_r;
        samples[at + 1] = p_i + q_i;
        samples[high1] = p_r - q_r;
        samples[high1 + 1] = p_i - q_i;
        p_r = w3_r * b_r + w3_i * b_i;
        p_i = w3_r * b_i - w3_i * b_r;
        q_r = m3_r * d_r + m3_i * d_i;
        q_i = m3_r * d_i - m3_i * d_r;
        samples[high2] = p_r + q_r;
        samples[high2 + 1] = p_i + q_i;
        samples[high3] = p_r - q_r;
        samples[high3 + 1] = p_i - q_i;

        low = step - at;
        high1 = low + step;
        high2 = high1 + step;
        high3 = high2 + step;
        a_r = samples[low] - samples[high2 + 1];
        a_i = samples[low + 1] + samples[high2];
        b_r = samples[low] + samples[high2 + 1];
        b_i = samples[low + 1] - samples[high2];
        c_r = samples[high1] - samples[high3 + 1];
        c_i = samples[high1 + 1] + samples[high3];
        d_r = samples[high1] + samples[high3 + 1];
        d_i = samples[high1 + 1] - samples[high3];
        p_r = m1_i * a_r - m1_r * a_i;
        p_i = m1_i * a_i + m1_r * a_r;
        q_r = w1_i * c_r - w1_r * c_i;
        q_i = w1_i * c_i + w1_r * c_r;
        samples[low] = p_r + q_r;
        samples[low + 1] = p_i + q_i;
        samples[high1] = p_r - q_r;
        samples[high1 + 1] = p_i - q_i;
        p_r = m3_i * b_r + m3_r * b_i;
        p_i = m3_i * b_i - m3_r * b_r;
        q_r = w3_i * d_r + w3_r * d_i;
        q_i = w3_i * d_i - w3_r * d_r;
        samples[high2] = p_r + q_r;
        samples[high2 + 1] = p_i + q_i;
        samples[high3] = p_r - q_r;
        samples[high3 + 1] = p_i - q_i;
    }

    w1_r = weights[step];
    w1_i = weights[step + 1];
    low = half;
    high1 = low + step;
    high2 = high1 + step;
    high3 = high2 + step;
    a_r = samples[low] - samples[high2 + 1];
    a_i = samples[low + 1] + samples[high2];
    b_r = samples[low] + samples[high2 + 1];
    b_i = samples[low + 1] - samples[high2];
    c_r = samples[high1] - samples[high3 + 1];
    c_i = samples[high1 + 1] + samples[high3];
    d_r = samples[high1] + samples[high3 + 1];
    d_i = samples[high1 + 1] - samples[high3];
    p_r = w1_r * a_r - w1_i * a_i;
    p_i = w1_r * a_i + w1_i * a_r;
    q_r = w1_i * c_r - w1_r * c_i;
    q_i = w1_i * c_i + w1_r * c_r;
    samples[low] = p_r + q_r;
    samples[low + 1] = p_i + q_i;
    samples[high1] = p_r - q_r;
    samples[high1 + 1] = p_i - q_i;
    p_r = w1_i * b_r - w1_r * b_i;
    p_i = w1_i * b_i + w1_r * b_r;
    q_r = w1_r * d_r - w1_i * d_i;
    q_i = w1_r * d_i + w1_i * d_r;
    samples[high2] = p_r - q_r;
    samples[high2 + 1] = p_i - q_i;
    samples[high3] = p_r + q_r;
    samples[high3 + 1] = p_i + q_i;
}
