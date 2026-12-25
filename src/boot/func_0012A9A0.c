/* func_0012A9A0 -- 172 bytes.
 *
 * A function of the boot executable at 0x0012A9A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds 256 mixed stereo samples to a 16-bit buffer whose first 256 samples
 * are the left channel and whose next 256 are the right one. The mixed values
 * have 11 more fraction bits, and the sums are limited to plus and minus
 * 32767.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/mixtoflat256format.c.
 */

#define SATURATE(sample) ((sample) > 0x3FFF7FF ? 32767 : (sample) <= -0x3FFF800 ? -32767 : (sample) >> 11)

void func_0012A9A0(short *out, int *mix)
{
    short *left = out;
    short *right = out + 256;
    int i;

    for (i = 0; i < 256; i++) {
        int left_sample = (*left << 11) + mix[0];
        int right_sample;

        *left++ = SATURATE(left_sample);
        right_sample = (*right << 11) + mix[1];
        *right++ = SATURATE(right_sample);
        mix += 2;
    }
}
