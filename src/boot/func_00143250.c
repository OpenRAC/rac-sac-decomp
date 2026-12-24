/* func_00143250 -- 972 bytes.
 *
 * A function of the boot executable at 0x00143250; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the loop start and the loop end of a channel. Each is given in
 * milliseconds (unit 1), samples (2) or bytes (4), is converted to samples
 * and passed to method 24 of every voice as start and length. Returns 36 when
 * the channel has no voice, 25 for another unit, 37 without a sound or when
 * the end does not come after the start, otherwise the first error of a voice
 * or 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, unsigned int start, unsigned int length);
} Method;
typedef struct Sound {
    char pad_00[0x14];
    int format;             /* 0x14 */
    char pad_18[0x28];
    int channels;           /* 0x40 */
    int unk_44;
    float frequency;        /* 0x48 */
    char pad_4C[0x54];
    struct Sound *source;   /* 0xA0 */
} Sound;
typedef struct Real {
    char pad_00[0x14];
    Sound *sound;           /* 0x14 */
    char pad_18[0x34];
    Method *methods;        /* 0x4C */
} Real;
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
} Channel;

extern int func_00152420(int format, int *bits);

static __inline__ int BytesToSamples(unsigned int bytes, unsigned int *samples, int channels, int format)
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

int func_00143250(Channel *self, unsigned int start, unsigned int startUnit, unsigned int end, unsigned int endUnit)
{
    int result = 0;
    int i;
    unsigned int first = 0;
    unsigned int last = 0;
    unsigned int length;
    Sound *sound;

    if (!self->reals[0]) return 36;
    if (startUnit != 1 && startUnit != 2 && startUnit != 4) return 25;
    if (endUnit != 1 && endUnit != 2 && endUnit != 4) return 25;
    sound = self->reals[0]->sound;
    if (!sound) return 37;
    sound = sound->source;
    if (startUnit == 2) first = start;
    else if (startUnit == 4) BytesToSamples(start, &first, sound->channels, sound->format);
    else if (startUnit == 1) first = (unsigned int)((float)start / 1000.0f * sound->frequency);
    if (endUnit == 2) last = end;
    else if (endUnit == 4) BytesToSamples(end, &last, sound->channels, sound->format);
    else if (endUnit == 1) last = (unsigned int)((float)end / 1000.0f * sound->frequency);
    if (first >= last) return 37;
    length = last - first + 1;
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int error = real->methods[24].call((char *)real + real->methods[24].delta, first, length);
        if (!result) result = error;
    }
    return result;
}
