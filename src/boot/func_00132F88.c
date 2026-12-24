/* func_00132F88 -- 264 bytes.
 *
 * A function of the boot executable at 0x00132F88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares the step values for mixing a stream into an output of another rate.
 * Computes the size of one input frame, the whole and fractional input steps
 * for each output frame, and flags for the channel and sample formats.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/init_mix_info.c.
 */

typedef struct {
    unsigned int initial_step;
    unsigned int whole_step;
    unsigned int fraction_even;
    unsigned int fraction;
    unsigned int volume[2];
    unsigned int flags;
} MixInfo;

extern unsigned int func_00128670(unsigned int multiplier, unsigned int value,
                                 unsigned int divisor);

static __inline__ int is_mono(unsigned int channels)
{
    if (channels < 2)
        return 1;
    return 0;
}

void func_00132F88(MixInfo *mix, unsigned int output_rate,
                   unsigned int input_rate, unsigned int output_channels,
                   unsigned int input_channels, unsigned int input_bits)
{
    unsigned int sample_size = is_mono(input_channels) ? 1 : 2;
    unsigned int flags;

    if (input_bits >= 9)
        sample_size <<= 1;

    if (output_rate < input_rate) {
        unsigned int frames = input_rate / output_rate;

        mix->whole_step = sample_size * frames;
        mix->fraction = func_00128670(0x80000000u,
                                      input_rate - frames * output_rate, output_rate);
        mix->initial_step = mix->whole_step + sample_size;
    } else {
        mix->initial_step = sample_size;
        mix->whole_step = 0;
        mix->fraction = func_00128670(0x80000000u, input_rate, output_rate);
    }

    mix->fraction_even = mix->fraction & ~1u;
    flags = is_mono(input_channels) ? 0 : 4;
    if (output_channels >= 2)
        flags |= 2;
    if (input_bits >= 9)
        flags |= 1;
    mix->flags = flags;
}
