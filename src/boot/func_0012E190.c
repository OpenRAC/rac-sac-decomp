/* func_0012E190 -- 752 bytes.
 *
 * A function of the boot executable at 0x0012E190; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts the complex values of a transform into bit-reversed order. First builds
 * the table of reversed block offsets, then swaps the pairs of values in
 * place, with one pattern when the number of complex values is an even power
 * of two and one for the others.
 *
 * The routine has the structure of bitrv2 in the public FFT package
 * of Takuya Ooura (copyright 1996-2001 Takuya Ooura; free to use, copy, modify
 * and distribute); see THIRD_PARTY_NOTICES.md.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB5EE8.c.
 */

void func_0012E190(int count, int *order, float *data)
{
    int length = count;
    int blocks = 1;
    int stride;
    int first;
    int second;
    int i;
    int j;
    float first_real;
    float first_imaginary;
    float second_real;
    float second_imaginary;

    order[0] = 0;
    while ((blocks << 3) < length) {
        length >>= 1;
        for (j = 0; j < blocks; j++)
            order[blocks + j] = order[j] + length;
        blocks <<= 1;
    }
    stride = 2 * blocks;
    if ((blocks << 3) == length) {
        for (i = 0; i < blocks; i++) {
            for (j = 0; j < i; j++) {
                first = 2 * j + order[i];
                second = 2 * i + order[j];
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second += 2 * stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second -= stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second += 2 * stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
            }
            first = 2 * i + stride + order[i];
            second = first + stride;
            first_real = data[first];
            first_imaginary = data[first + 1];
            second_real = data[second];
            second_imaginary = data[second + 1];
            data[first] = second_real;
            data[first + 1] = second_imaginary;
            data[second] = first_real;
            data[second + 1] = first_imaginary;
        }
    } else {
        for (i = 1; i < blocks; i++) {
            for (j = 0; j < i; j++) {
                first = 2 * j + order[i];
                second = 2 * i + order[j];
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
                first += stride;
                second += stride;
                first_real = data[first];
                first_imaginary = data[first + 1];
                second_real = data[second];
                second_imaginary = data[second + 1];
                data[first] = second_real;
                data[first + 1] = second_imaginary;
                data[second] = first_real;
                data[second + 1] = first_imaginary;
            }
        }
    }
}
