/* func_001518B0 -- 824 bytes.
 *
 * Gives the first and the last position of the loop of a sound, each in a unit
 * of its own: 1 for milliseconds, 2 for samples or 4 for bytes. Either result
 * may be left out. Returns 25 for another unit, otherwise 0.
 *
 * The formats 9 and 10 are two cases with the same statements.
 * The compiler joins the two bodies after it has given out the registers, so the
 * retail code holds the statements once. The registers show that there were two:
 * the compiler serves the variables in the order of their number of uses, and
 * with one common body the format comes before the two lengths.
 */

extern "C" int func_00152420(int format, int *bits);

/* Turns a number of samples into a number of bytes for all channels. */
static inline int BytesFromSamples(unsigned int samples, unsigned int *bytes, int channels, int format)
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

class Sound {
public:
    int func_001518B0(unsigned int *start, int startUnit, unsigned int *end, int endUnit);
    int getBytes(unsigned int samples, unsigned int *bytes)
    {
        return BytesFromSamples(samples, bytes, channels, format);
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

int Sound::func_001518B0(unsigned int *start, int startUnit, unsigned int *end, int endUnit)
{
    if (startUnit != 1 && startUnit != 2 && startUnit != 4) return 25;
    if (endUnit != 1 && endUnit != 2 && endUnit != 4) return 25;

    if (start) {
        if (startUnit == 2) {
            *start = loopStart;
        } else if (startUnit == 4) {
            getBytes(loopStart, start);
        } else if (startUnit == 1) {
            *start = (unsigned int)((float)loopStart * 1000.0f / rate);
        }
    }
    if (end) {
        unsigned int last = loopStart + loopLength - 1;

        if (endUnit == 2) {
            *end = last;
        } else if (endUnit == 4) {
            getBytes(last, end);
        } else if (endUnit == 1) {
            *end = (unsigned int)((float)last * 1000.0f / rate);
        }
    }
    return 0;
}
