/* func_0012E480 -- 932 bytes.
 *
 * A function of the boot executable at 0x0012E480; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts complex samples into bit-reversed order in place and negates every
 * imaginary part. It first builds the table of row offsets in the integer work
 * array and then exchanges the pairs, with separate code for block sizes that
 * are an even or an odd power of two.
 *
 * The routine has the structure of bitrv2conj in the public FFT package
 * of Takuya Ooura (copyright 1996-2001 Takuya Ooura; free to use, copy, modify
 * and distribute); see THIRD_PARTY_NOTICES.md.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB61D8.c.
 */

void func_0012E480(int count, int *offsets, float *samples)
{
    int first, second;
    int column, row, length, size, step;
    float first_r, first_i, second_r, second_i;

    offsets[0] = 0;
    length = count;
    size = 1;
    while ((size << 3) < length) {
        length >>= 1;
        for (column = 0; column < size; column++)
            offsets[size + column] = offsets[column] + length;
        size <<= 1;
    }
    step = 2 * size;
    if ((size << 3) == length) {
        for (row = 0; row < size; row++) {
            for (column = 0; column < row; column++) {
                first = 2 * column + offsets[row];
                second = 2 * row + offsets[column];
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second += 2 * step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second -= step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second += 2 * step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
            }
            second = 2 * row + offsets[row];
            samples[second + 1] = -samples[second + 1];
            first = second + step;
            second = first + step;
            first_r = samples[first];
            first_i = -samples[first + 1];
            second_r = samples[second];
            second_i = -samples[second + 1];
            samples[first] = second_r;
            samples[first + 1] = second_i;
            samples[second] = first_r;
            samples[second + 1] = first_i;
            second += step;
            samples[second + 1] = -samples[second + 1];
        }
    } else {
        samples[1] = -samples[1];
        samples[step + 1] = -samples[step + 1];
        for (row = 1; row < size; row++) {
            for (column = 0; column < row; column++) {
                first = 2 * column + offsets[row];
                second = 2 * row + offsets[column];
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
                first += step;
                second += step;
                first_r = samples[first];
                first_i = -samples[first + 1];
                second_r = samples[second];
                second_i = -samples[second + 1];
                samples[first] = second_r;
                samples[first + 1] = second_i;
                samples[second] = first_r;
                samples[second + 1] = first_i;
            }
            second = 2 * row + offsets[row];
            samples[second + 1] = -samples[second + 1];
            samples[second + step + 1] = -samples[second + step + 1];
        }
    }
}
