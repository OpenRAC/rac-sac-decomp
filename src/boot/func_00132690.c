/* func_00132690 -- 172 bytes.
 *
 * A function of the boot executable at 0x00132690; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Applies the cosine weights of the discrete cosine transform to the samples
 * in place: each mirrored pair is combined with the difference and the sum of
 * two table entries, and the middle sample is scaled by the first entry.
 *
 * The routine has the structure of dctsub in the public FFT package of Takuya
 * Ooura (Copyright Takuya Ooura, 1996-2001), rewritten here for single
 * precision. The package may be used, copied, modified and distributed for any
 * purpose without fee; see THIRD_PARTY_NOTICES.md.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EBA3E8.c.
 */
void func_00132690(int count, float *samples, int table_size, const float *cosines)
{
    int half;
    int step;
    int column;
    int low;
    int high;
    float weight_r, weight_i;
    float turned;

    half = count >> 1;
    step = table_size / count;
    column = 0;
    for (low = 1; low < half; low++) {
        high = count - low;
        column += step;
        weight_r = cosines[column] - cosines[table_size - column];
        weight_i = cosines[column] + cosines[table_size - column];
        turned = weight_i * samples[low] - weight_r * samples[high];
        samples[low] = weight_r * samples[low] + weight_i * samples[high];
        samples[high] = turned;
    }
    samples[half] *= cosines[0];
}
