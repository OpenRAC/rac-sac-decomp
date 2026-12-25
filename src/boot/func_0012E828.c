/* func_0012E828 -- 2048 bytes.
 *
 * Runs the first pass of the forward complex transform in place. The table
 * holds the weights for every second pair of samples only; the weights
 * between them are computed from two neighboring entries and two scale
 * factors. Two pairs from each end of a quarter are handled in each step.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB6580.c.
 */

/* Reconstructed from the game program; the routine has the structure of the
 * public Ooura FFT package (see THIRD_PARTY_NOTICES.md).
 */
void func_0012E828(int count, float *samples, const float *weights)
{
    int low, high1, high2, high3;
    int at, half, step, column;
    float diagonal, scale1, scale3, w1_r, w1_i, w3_r, w3_i, n1_r, n1_i, n3_r, n3_i;
    float a_r, a_i, b_r, b_i, c_r, c_i, d_r, d_i;
    float e_r, e_i, f_r, f_i, g_r, g_i, h_r, h_i;

    half = count >> 3;
    step = 2 * half;
    high1 = step;
    high2 = high1 + step;
    high3 = high2 + step;
    a_r = samples[0] + samples[high2];
    a_i = samples[1] + samples[high2 + 1];
    b_r = samples[0] - samples[high2];
    b_i = samples[1] - samples[high2 + 1];
    c_r = samples[high1] + samples[high3];
    c_i = samples[high1 + 1] + samples[high3 + 1];
    d_r = samples[high1] - samples[high3];
    d_i = samples[high1 + 1] - samples[high3 + 1];
    samples[0] = a_r + c_r;
    samples[1] = a_i + c_i;
    samples[high1] = a_r - c_r;
    samples[high1 + 1] = a_i - c_i;
    samples[high2] = b_r - d_i;
    samples[high2 + 1] = b_i + d_r;
    samples[high3] = b_r + d_i;
    samples[high3 + 1] = b_i - d_r;

    diagonal = weights[1];
    scale1 = weights[2];
    scale3 = weights[3];
    n1_r = 1.0f;
    n1_i = 0.0f;
    n3_r = 1.0f;
    n3_i = 0.0f;
    column = 0;
    for (at = 2; at < half - 2; at += 4) {
        column += 4;
        w1_r = scale1 * (n1_r + weights[column]);
        w1_i = scale1 * (n1_i + weights[column + 1]);
        w3_r = scale3 * (n3_r + weights[column + 2]);
        w3_i = scale3 * (n3_i - weights[column + 3]);
        n1_r = weights[column];
        n1_i = weights[column + 1];
        n3_r = weights[column + 2];
        n3_i = -weights[column + 3];

        high1 = at + step;
        high2 = high1 + step;
        high3 = high2 + step;
        a_r = samples[at] + samples[high2];
        a_i = samples[at + 1] + samples[high2 + 1];
        b_r = samples[at] - samples[high2];
        b_i = samples[at + 1] - samples[high2 + 1];
        e_r = samples[at + 2] + samples[high2 + 2];
        e_i = samples[at + 3] + samples[high2 + 3];
        f_r = samples[at + 2] - samples[high2 + 2];
        f_i = samples[at + 3] - samples[high2 + 3];
        c_r = samples[high1] + samples[high3];
        c_i = samples[high1 + 1] + samples[high3 + 1];
        d_r = samples[high1] - samples[high3];
        d_i = samples[high1 + 1] - samples[high3 + 1];
        g_r = samples[high1 + 2] + samples[high3 + 2];
        g_i = samples[high1 + 3] + samples[high3 + 3];
        h_r = samples[high1 + 2] - samples[high3 + 2];
        h_i = samples[high1 + 3] - samples[high3 + 3];
        samples[at] = a_r + c_r;
        samples[at + 1] = a_i + c_i;
        samples[at + 2] = e_r + g_r;
        samples[at + 3] = e_i + g_i;
        samples[high1] = a_r - c_r;
        samples[high1 + 1] = a_i - c_i;
        samples[high1 + 2] = e_r - g_r;
        samples[high1 + 3] = e_i - g_i;
        a_r = b_r - d_i;
        a_i = b_i + d_r;
        samples[high2] = w1_r * a_r - w1_i * a_i;
        samples[high2 + 1] = w1_r * a_i + w1_i * a_r;
        a_r = f_r - h_i;
        a_i = f_i + h_r;
        samples[high2 + 2] = n1_r * a_r - n1_i * a_i;
        samples[high2 + 3] = n1_r * a_i + n1_i * a_r;
        a_r = b_r + d_i;
        a_i = b_i - d_r;
        samples[high3] = w3_r * a_r + w3_i * a_i;
        samples[high3 + 1] = w3_r * a_i - w3_i * a_r;
        a_r = f_r + h_i;
        a_i = f_i - h_r;
        samples[high3 + 2] = n3_r * a_r + n3_i * a_i;
        samples[high3 + 3] = n3_r * a_i - n3_i * a_r;

        low = step - at;
        high1 = low + step;
        high2 = high1 + step;
        high3 = high2 + step;
        a_r = samples[low] + samples[high2];
        a_i = samples[low + 1] + samples[high2 + 1];
        b_r = samples[low] - samples[high2];
        b_i = samples[low + 1] - samples[high2 + 1];
        e_r = samples[low - 2] + samples[high2 - 2];
        e_i = samples[low - 1] + samples[high2 - 1];
        f_r = samples[low - 2] - samples[high2 - 2];
        f_i = samples[low - 1] - samples[high2 - 1];
        c_r = samples[high1] + samples[high3];
        c_i = samples[high1 + 1] + samples[high3 + 1];
        d_r = samples[high1] - samples[high3];
        d_i = samples[high1 + 1] - samples[high3 + 1];
        g_r = samples[high1 - 2] + samples[high3 - 2];
        g_i = samples[high1 - 1] + samples[high3 - 1];
        h_r = samples[high1 - 2] - samples[high3 - 2];
        h_i = samples[high1 - 1] - samples[high3 - 1];
        samples[low] = a_r + c_r;
        samples[low + 1] = a_i + c_i;
        samples[low - 2] = e_r + g_r;
        samples[low - 1] = e_i + g_i;
        samples[high1] = a_r - c_r;
        samples[high1 + 1] = a_i - c_i;
        samples[high1 - 2] = e_r - g_r;
        samples[high1 - 1] = e_i - g_i;
        a_r = b_r - d_i;
        a_i = b_i + d_r;
        samples[high2] = w1_i * a_r - w1_r * a_i;
        samples[high2 + 1] = w1_i * a_i + w1_r * a_r;
        a_r = f_r - h_i;
        a_i = f_i + h_r;
        samples[high2 - 2] = n1_i * a_r - n1_r * a_i;
        samples[high2 - 1] = n1_i * a_i + n1_r * a_r;
        a_r = b_r + d_i;
        a_i = b_i - d_r;
        samples[high3] = w3_i * a_r + w3_r * a_i;
        samples[high3 + 1] = w3_i * a_i - w3_r * a_r;
        a_r = f_r + h_i;
        a_i = f_i - h_r;
        samples[high3 - 2] = n3_i * a_r + n3_r * a_i;
        samples[high3 - 1] = n3_i * a_i - n3_r * a_r;
    }

    w1_r = scale1 * (n1_r + diagonal);
    w1_i = scale1 * (n1_i + diagonal);
    w3_r = scale3 * (n3_r - diagonal);
    w3_i = scale3 * (n3_i - diagonal);
    low = half;
    high1 = low + step;
    high2 = high1 + step;
    high3 = high2 + step;
    a_r = samples[low - 2] + samples[high2 - 2];
    a_i = samples[low - 1] + samples[high2 - 1];
    b_r = samples[low - 2] - samples[high2 - 2];
    b_i = samples[low - 1] - samples[high2 - 1];
    c_r = samples[high1 - 2] + samples[high3 - 2];
    c_i = samples[high1 - 1] + samples[high3 - 1];
    d_r = samples[high1 - 2] - samples[high3 - 2];
    d_i = samples[high1 - 1] - samples[high3 - 1];
    samples[low - 2] = a_r + c_r;
    samples[low - 1] = a_i + c_i;
    samples[high1 - 2] = a_r - c_r;
    samples[high1 - 1] = a_i - c_i;
    a_r = b_r - d_i;
    a_i = b_i + d_r;
    samples[high2 - 2] = w1_r * a_r - w1_i * a_i;
    samples[high2 - 1] = w1_r * a_i + w1_i * a_r;
    a_r = b_r + d_i;
    a_i = b_i - d_r;
    samples[high3 - 2] = w3_r * a_r + w3_i * a_i;
    samples[high3 - 1] = w3_r * a_i - w3_i * a_r;

    a_r = samples[low] + samples[high2];
    a_i = samples[low + 1] + samples[high2 + 1];
    b_r = samples[low] - samples[high2];
    b_i = samples[low + 1] - samples[high2 + 1];
    c_r = samples[high1] + samples[high3];
    c_i = samples[high1 + 1] + samples[high3 + 1];
    d_r = samples[high1] - samples[high3];
    d_i = samples[high1 + 1] - samples[high3 + 1];
    samples[low] = a_r + c_r;
    samples[low + 1] = a_i + c_i;
    samples[high1] = a_r - c_r;
    samples[high1 + 1] = a_i - c_i;
    a_r = b_r - d_i;
    a_i = b_i + d_r;
    samples[high2] = diagonal * (a_r - a_i);
    samples[high2 + 1] = diagonal * (a_i + a_r);
    a_r = b_r + d_i;
    a_i = b_i - d_r;
    samples[high3] = -diagonal * (a_r + a_i);
    samples[high3 + 1] = -diagonal * (a_i - a_r);

    a_r = samples[low + 2] + samples[high2 + 2];
    a_i = samples[low + 3] + samples[high2 + 3];
    b_r = samples[low + 2] - samples[high2 + 2];
    b_i = samples[low + 3] - samples[high2 + 3];
    c_r = samples[high1 + 2] + samples[high3 + 2];
    c_i = samples[high1 + 3] + samples[high3 + 3];
    d_r = samples[high1 + 2] - samples[high3 + 2];
    d_i = samples[high1 + 3] - samples[high3 + 3];
    samples[low + 2] = a_r + c_r;
    samples[low + 3] = a_i + c_i;
    samples[high1 + 2] = a_r - c_r;
    samples[high1 + 3] = a_i - c_i;
    a_r = b_r - d_i;
    a_i = b_i + d_r;
    samples[high2 + 2] = w1_i * a_r - w1_r * a_i;
    samples[high2 + 3] = w1_i * a_i + w1_r * a_r;
    a_r = b_r + d_i;
    a_i = b_i - d_r;
    samples[high3 + 2] = w3_i * a_r + w3_r * a_i;
    samples[high3 + 3] = w3_i * a_i - w3_r * a_r;
}
