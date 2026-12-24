/* func_001322C8 -- 132 bytes.
 *
 * A function of the boot executable at 0x001322C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms four complex samples, stored as eight values, in place. It forms
 * the sums and differences of the samples two apart and combines them with the
 * sign of the forward direction.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EBA020.c.
 */

void func_001322C8(float *samples)
{
    float sum02_r, sum02_i, diff02_r, diff02_i;
    float sum13_r, sum13_i, diff13_r, diff13_i;

    sum02_r = samples[0] + samples[4];
    sum02_i = samples[1] + samples[5];
    diff02_r = samples[0] - samples[4];
    diff02_i = samples[1] - samples[5];
    sum13_r = samples[2] + samples[6];
    sum13_i = samples[3] + samples[7];
    diff13_r = samples[2] - samples[6];
    diff13_i = samples[3] - samples[7];
    samples[0] = sum02_r + sum13_r;
    samples[1] = sum02_i + sum13_i;
    samples[4] = sum02_r - sum13_r;
    samples[5] = sum02_i - sum13_i;
    samples[2] = diff02_r - diff13_i;
    samples[3] = diff02_i + diff13_r;
    samples[6] = diff02_r + diff13_i;
    samples[7] = diff02_i - diff13_r;
}
