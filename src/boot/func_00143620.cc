/* func_00143620 -- 880 bytes.
 *
 * Gives the first and the last position of the loop of a playing channel, each
 * in a unit of its own: 1 for milliseconds, 2 for samples or 4 for bytes.
 * Either result may be left out. Returns 36 when the channel is not in use, 25
 * for another unit, 37 when no sound is attached, otherwise 0.
 *
 * The formats 9 and 10 are two cases with the same statements, as in the other
 * conversions of the library. The compiler joins the two bodies after it has
 * given out the registers, so the retail code holds the statements once. The
 * registers show that there were two: the compiler serves the variables in the
 * order of their number of uses, and with one common body the format comes
 * before the number of samples in the conversion of the start.
 */

typedef struct Sound {
    char pad_00[0x14];
    int format;                 /* 0x14 */
    char pad_18[0x28];
    int channels;               /* 0x40 */
    char pad_44[0x4];
    float rate;                 /* 0x48 */
    char pad_4C[0x54];
    struct Sound *data;         /* 0xA0: the sound that holds the samples */
} Sound;

typedef struct {
    char pad_00[0x14];
    Sound *sound;          /* 0x14 */
    char pad_18[0x1C];
    unsigned int loopStart;     /* 0x34 */
    unsigned int loopLength;    /* 0x38 */
} Voice;

typedef struct {
    char pad_00[0x34];
    Voice *voice;               /* 0x34 */
} Channel;

extern "C" int func_00152420(int format, int *bits);

static __inline__ int SamplesToBytes(unsigned int samples, unsigned int *bytes, int channels, int format)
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

static __inline__ int GetBytes(Sound *self, unsigned int samples, unsigned int *bytes)
{
    return SamplesToBytes(samples, bytes, self->channels, self->format);
}

extern "C" int func_00143620(Channel *self, unsigned int *start, int startUnit, unsigned int *end, int endUnit)
{
    Sound *sound;

    if (!self->voice) return 36;
    if (startUnit != 1 && startUnit != 2 && startUnit != 4) return 25;
    if (endUnit != 1 && endUnit != 2 && endUnit != 4) return 25;
    sound = self->voice->sound;
    if (!sound) return 37;
    sound = sound->data;

    if (start) {
        if (startUnit == 2) {
            *start = self->voice->loopStart;
        } else if (startUnit == 4) {
            GetBytes(sound, self->voice->loopStart, start);
        } else if (startUnit == 1) {
            *start = (unsigned int)((float)self->voice->loopStart * 1000.0f / sound->rate);
        }
    }
    if (end) {
        unsigned int last = self->voice->loopStart + self->voice->loopLength - 1;

        if (endUnit == 2) {
            *end = last;
        } else if (endUnit == 4) {
            GetBytes(sound, last, end);
        } else if (endUnit == 1) {
            *end = (unsigned int)((float)last * 1000.0f / sound->rate);
        }
    }
    return 0;
}
