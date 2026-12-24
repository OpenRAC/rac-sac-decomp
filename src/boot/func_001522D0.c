/* func_001522D0 -- 300 bytes.
 *
 * A function of the boot executable at 0x001522D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a length in bytes to a length in samples. A format with a fixed
 * number of bits per sample is converted with that number; the block formats
 * 6, 7 and 8 hold 14 samples in 8 bytes, 64 in 36 and 28 in 16. The result is
 * divided by the number of channels, except for the formats 9 and 10, where
 * the length is passed on unchanged. Returns 37 without channels, 25 for an
 * unknown format, otherwise 0.
 */

extern int func_00152420(int format, int *bits);

int func_001522D0(unsigned int bytes, unsigned int *samples, int channels, int format)
{
    int bits = 0;

    if (!channels) return 37;
    func_00152420(format, &bits);
    if (bits) {
        *samples = (unsigned long long)bytes * 8 / bits;
    } else {
        switch (format) {
        case 6:
            *samples = bytes * 14 / 8;
            break;
        case 7:
            *samples = bytes * 64 / 36;
            break;
        case 8:
            *samples = bytes * 28 / 16;
            break;
        case 9:
        case 10:
            *samples = bytes;
            return 0;
        case 0:
            *samples = 0;
            break;
        default:
            return 25;
        }
    }
    *samples /= channels;
    return 0;
}
