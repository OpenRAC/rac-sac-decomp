/* func_00131F38 -- 208 bytes.
 *
 * A function of the boot executable at 0x00131F38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the coefficients of a real transform into the input of the backward
 * complex transform, in place: each mirrored pair of complex values is
 * corrected by one common change computed from two table entries.
 *
 * The routine has the structure of rftbsub in the public FFT package of Takuya
 * Ooura (Copyright Takuya Ooura, 1996-2001), rewritten here for single
 * precision. The package may be used, copied, modified and distributed for any
 * purpose without fee; see THIRD_PARTY_NOTICES.md.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB9C90.c.
 */

void func_00131F38(int count, float *samples, int table_size, const float *cosines)
{
    int half;
    int step;
    int column;
    int low;
    int high;
    float weight_r, weight_i;
    float value_r, value_i;
    float change_r, change_i;

    half = count >> 1;
    step = 2 * table_size / half;
    column = 0;
    for (low = 2; low < half; low += 2) {
        high = count - low;
        column += step;
        weight_r = 0.5f - cosines[table_size - column];
        weight_i = cosines[column];
        value_r = samples[low] - samples[high];
        value_i = samples[low + 1] + samples[high + 1];
        change_r = weight_r * value_r + weight_i * value_i;
        change_i = weight_r * value_i - weight_i * value_r;
        samples[low] -= change_r;
        samples[low + 1] -= change_i;
        samples[high] += change_r;
        samples[high + 1] -= change_i;
    }
}
