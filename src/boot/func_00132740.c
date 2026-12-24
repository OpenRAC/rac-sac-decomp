/* func_00132740 -- 2116 bytes.
 *
 * A function of the boot executable at 0x00132740; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Mixes one stream of samples into a buffer of 32-bit output samples of another
 * rate. The flags of the mix record select one of 16 loops: 8 or 16 bits, mono
 * or stereo input, mono or stereo output, fixed or given volumes. After each
 * output frame the input moves by the larger or the smaller step, chosen by the
 * top bit of a 31-bit fraction. It stops at the end of either buffer and stores
 * back both pointers and the position, whose lowest bit marks an input step
 * that is still to be done. The loops that reduce stereo input to mono
 * overwrite the output instead of adding to it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/simp_mix.c.
 */

typedef struct {
    int steps[2];           /* the larger and the smaller step */
    int position;
    int fraction;
    int volume[2];
    unsigned int flags;
} MixInfo;

/* Goes to the next output frame and moves the input by the step of the current position. */
#define NEXT_FRAME(channels) \
    out += (channels); \
    in += steps[position >> 31]; \
    position = (position & 0x7FFFFFFFu) + fraction

#define SAMPLE8(index) (in[index] - 128)
#define SAMPLE16(index) (((short *)in)[index])

void func_00132740(MixInfo *mix, int **output, unsigned char **input,
              int output_size, int input_size)
{
    int *steps = &mix->steps[1];
    int *out = *output;
    unsigned char *in = *input;
    int *out_end = (int *)((char *)out + output_size);
    unsigned char *in_end = in + input_size;
    int position = mix->position;
    int fraction = mix->fraction;
    int left = mix->volume[0];
    int right = mix->volume[1];

    if (position & 1) {
        position &= ~1;
        in += mix->steps[1];
    }

    switch (mix->flags) {
    case 0:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE8(0) << 19;
            NEXT_FRAME(1);
        }
        break;
    case 1:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE16(0) << 11;
            NEXT_FRAME(1);
        }
        break;
    case 2:
        while (in < in_end && out < out_end) {
            int sample = SAMPLE8(0) << 19;

            out[0] += sample;
            out[1] += sample;
            NEXT_FRAME(2);
        }
        break;
    case 3:
        while (in < in_end && out < out_end) {
            int sample = SAMPLE16(0) << 11;

            out[0] += sample;
            out[1] += sample;
            NEXT_FRAME(2);
        }
        break;
    case 4:
        while (in < in_end && out < out_end) {
            out[0] = (in[0] + in[1] - 256) << 19;
            NEXT_FRAME(1);
        }
        break;
    case 5:
        while (in < in_end && out < out_end) {
            out[0] = (SAMPLE16(0) + SAMPLE16(1)) << 11;
            NEXT_FRAME(1);
        }
        break;
    case 6:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE8(0) << 19;
            out[1] += SAMPLE8(1) << 19;
            NEXT_FRAME(2);
        }
        break;
    case 7:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE16(0) << 11;
            out[1] += SAMPLE16(1) << 11;
            NEXT_FRAME(2);
        }
        break;
    case 8:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE8(0) * left;
            NEXT_FRAME(1);
        }
        break;
    case 9:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE16(0) * left;
            NEXT_FRAME(1);
        }
        break;
    case 10:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE8(0) * left;
            out[1] += SAMPLE8(0) * right;
            NEXT_FRAME(2);
        }
        break;
    case 11:
        while (in < in_end && out < out_end) {
            int sample = SAMPLE16(0);

            out[0] += sample * left;
            out[1] += sample * right;
            NEXT_FRAME(2);
        }
        break;
    case 12: {
        int bias = (left + right) * 128;

        while (in < in_end && out < out_end) {
            out[0] = in[0] * left + in[1] * right - bias;
            NEXT_FRAME(1);
        }
        break;
    }
    case 13:
        while (in < in_end && out < out_end) {
            out[0] = SAMPLE16(0) * left + SAMPLE16(1) * right;
            NEXT_FRAME(1);
        }
        break;
    case 14:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE8(0) * left;
            out[1] += SAMPLE8(1) * right;
            NEXT_FRAME(2);
        }
        break;
    case 15:
        while (in < in_end && out < out_end) {
            out[0] += SAMPLE16(0) * left;
            out[1] += SAMPLE16(1) * right;
            NEXT_FRAME(2);
        }
        break;
    }

    position &= ~1;
    if (in > in_end) {
        in = in_end;
        position |= 1;
    }
    *output = out;
    *input = in;
    mix->position = position;
}
