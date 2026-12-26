/* func_00151518 -- 916 bytes.
 *
 * Sets the loop of a sound from its first and last position, each in a unit of
 * its own: 1 for milliseconds, 2 for samples or 4 for bytes. A start past the
 * end of the sound becomes 0; an end past it, or an end of 0, becomes the last
 * sample. Returns 25 for another unit, 37 when the start is not below the end,
 * otherwise 0.
 *
 * The formats 9 and 10 are two cases with the same statements.
 * The compiler joins the two bodies after it has given out the registers, so the
 * retail code holds the statements once. The registers show that there were two:
 * the compiler serves the variables in the order of their number of uses, and
 * with one common body the format comes before the two lengths.
 */

extern "C" int func_00152420(int format, int *bits);

/* Turns a number of bytes into a number of samples. */
static inline int SamplesFromBytes(unsigned int bytes, unsigned int *samples, int channels, int format)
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
            *samples = bytes;
            return 0;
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

class Sound {
public:
    int func_00151518(unsigned int start, int startUnit, unsigned int end, int endUnit);
    int getSamples(unsigned int bytes, unsigned int *samples)
    {
        return SamplesFromBytes(bytes, samples, channels, format);
    }

    char pad_00[0x14];
    int format;                 /* 0x14 */
    char pad_18[0xC];
    unsigned int length;        /* 0x24 */
    char pad_28[0x4];
    unsigned int loopStart;     /* 0x2C */
    unsigned int loopLength;    /* 0x30 */
    char pad_34[0xC];
    int channels;               /* 0x40 */
    char pad_44[0x4];
    float rate;                 /* 0x48 */
};

int Sound::func_00151518(unsigned int start, int startUnit, unsigned int end, int endUnit)
{
    unsigned int first = 0;
    unsigned int last = 0;

    if (startUnit != 1 && startUnit != 2 && startUnit != 4) return 25;
    if (endUnit != 1 && endUnit != 2 && endUnit != 4) return 25;

    if (startUnit == 2) {
        first = start;
    } else if (startUnit == 4) {
        getSamples(start, &first);
    } else if (startUnit == 1) {
        first = (unsigned int)((float)start / 1000.0f * rate);
    }
    if (endUnit == 2) {
        last = end;
    } else if (endUnit == 4) {
        getSamples(end, &last);
    } else if (endUnit == 1) {
        last = (unsigned int)((float)end / 1000.0f * rate);
    }

    if (first >= length) first = 0;
    if (last >= length) last = length - 1;
    if (last == 0) last = length - 1;
    if (first >= last) return 37;
    loopStart = first;
    loopLength = last - first + 1;
    return 0;
}
