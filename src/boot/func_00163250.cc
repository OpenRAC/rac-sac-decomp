/* func_00163250 -- 1508 bytes.
 *
 * Moves a codec to a position in one of its sounds; a negative index means the
 * current sound. A position in milliseconds, in samples or in bytes is
 * converted to the first unit that the codec supports, in the order samples,
 * bytes, milliseconds, even when the codec also supports the unit it came in.
 * A position in any other unit is not converted. Returns 0, 25 when the codec
 * does not support the unit, 37 for a sound that does not exist, 79 for a codec
 * that cannot seek, or the error of the codec. Error 22 of the codec counts as
 * success.
 *
 * The formats 9 and 10 are two cases with the same statements.
 * The compiler joins the two bodies after it has given out the registers, so the
 * retail code holds the statements once. With one common body the compiler also
 * joins the two conversions to bytes, which the retail code holds apart.
 */

struct Description {
    char name[0x100];           /* 0x000 */
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    int frequency;              /* 0x108 */
    unsigned int lengthBytes;   /* 0x10C */
    unsigned int length;        /* 0x110 */
    unsigned int blockAlign;    /* 0x114 */
    int loopStart;              /* 0x118 */
    int loopEnd;                /* 0x11C */
    unsigned int mode;          /* 0x120 */
    unsigned int speakers;      /* 0x124 */
};                              /* 0x128 */

struct CodecState {
    int count;                  /* 0x00 */
    char pad_04[0x34];
    unsigned int units;         /* 0x38 */
    char pad_3C[0x10];
    int (*setPosition)(CodecState *self, int index, unsigned int position, unsigned int unit); /* 0x4C */
    char pad_50[8];
    int (*describe)(CodecState *self, int index, Description *description); /* 0x58 */
};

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

class Codec {
public:
    int func_00163250(int index, unsigned int position, unsigned int unit);

    char pad_00[0x1C];
    CodecState state;           /* 0x1C */
    char pad_78[0x4C];
    int current;                /* 0xC4 */
    char pad_C8[0x20];
    int unk_E8;                 /* 0xE8 */
};

enum {
    UNIT_MILLISECONDS = 1,
    UNIT_SAMPLES = 2,
    UNIT_BYTES = 4
};

int Codec::func_00163250(int index, unsigned int position, unsigned int unit)
{
    Description description;
    int result;

    if (state.count && index >= state.count) return 37;
    if (!state.setPosition) return 79;
    if (index < 0) index = current;
    if (!state.count) index = 0;
    result = state.describe(&state, index, &description);
    if (result) return result;
    if (state.units & UNIT_SAMPLES) {
        if (unit & UNIT_BYTES) {
            SamplesFromBytes(position, &position, description.channels, description.format);
            unit = UNIT_SAMPLES;
        } else if (unit & UNIT_MILLISECONDS) {
            position = (float)position / 1000.0f * (float)description.frequency;
            unit = UNIT_SAMPLES;
        }
    } else if (state.units & UNIT_BYTES) {
        if (unit & UNIT_SAMPLES) {
            BytesFromSamples(position, &position, description.channels, description.format);
            unit = UNIT_BYTES;
        } else if (unit & UNIT_MILLISECONDS) {
            position = (float)position / 1000.0f * (float)description.frequency;
            BytesFromSamples(position, &position, description.channels, description.format);
            unit = UNIT_BYTES;
        }
    } else if (state.units & UNIT_MILLISECONDS) {
        if (unit & UNIT_SAMPLES) {
            position = (float)position / (float)description.frequency * 1000.0f;
            unit = UNIT_MILLISECONDS;
        } else if (unit & UNIT_BYTES) {
            SamplesFromBytes(position, &position, description.channels, description.format);
            position = (float)position / (float)description.frequency * 1000.0f;
            unit = UNIT_MILLISECONDS;
        }
    }
    if (!(unit & state.units)) return 25;
    unk_E8 = 0;
    result = state.setPosition(&state, index, position, unit);
    if (result && result != 22) return result;
    current = index;
    return 0;
}
