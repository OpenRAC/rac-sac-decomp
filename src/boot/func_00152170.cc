/* func_00152170 -- 300 bytes.
 *
 * Converts a length in samples to a length in bytes. A format with a fixed
 * number of bits per sample is converted with that number; the block formats
 * 6, 7 and 8 hold 14 samples in 8 bytes, 64 in 36 and 28 in 16, and a started
 * block counts whole. The result is multiplied by the number of channels,
 * except for the formats 9 and 10, where the length is passed on unchanged.
 * Returns 25 for an unknown format, otherwise 0.
 *
 * The formats 9 and 10 are two cases with the same statements.
 * The compiler joins the two bodies after it has given out the registers, so the
 * retail code holds the statements once. The registers show that there were two:
 * the compiler serves the variables in the order of their number of uses, and
 * with one common body the format comes before the two lengths.
 */

extern "C" int func_00152420(int format, int *bits);

extern "C" int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format)
{
    int bits = 0;

    func_00152420(format, &bits);
    if (bits) {
        *bytes = (unsigned long long)samples * bits / 8;
    } else {
        switch (format) {
        case 6:
            *bytes = (samples + 13) / 14 * 8;
            break;
        case 7:
            *bytes = (samples + 63) / 64 * 36;
            break;
        case 8:
            *bytes = (samples + 27) / 28 * 16;
            break;
        case 9:
            *bytes = samples;
            return 0;
        case 10:
            *bytes = samples;
            return 0;
        case 0:
            *bytes = 0;
            break;
        default:
            return 25;
        }
    }
    *bytes *= channels;
    return 0;
}
