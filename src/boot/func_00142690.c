/* func_00142690 -- 1428 bytes.
 *
 * A function of the boot executable at 0x00142690; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a channel to a position, given in milliseconds (unit 1), samples (2),
 * bytes (4) or another unit of its sound. The units 0x10000, 0x20000 and
 * 0x40000 are the same three inside the current entry of the sound's sentence,
 * a list of its parts, and 0x100000 is the number of an entry; for these the
 * lengths of the entries in front are added. In a sound with a sentence the
 * voices are told the entry that holds the position. Then every voice gets the
 * position through method 22. Returns 36 when the channel has no voice, 37 for
 * a position out of range, the error of a failed query of the position, a
 * length or a format, the first error of a voice other than 37, or the result
 * of func_001404C8. The original code ignores the result of some of these
 * queries. It also tests the codec for null when it passes the address of its
 * part at offset 0x1C, although the codec was already read through.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Format {
    char name[0x100];
    int format;             /* 0x100 */
    int channels;           /* 0x104 */
    int frequency;          /* 0x108 */
    int unk_10C;
    unsigned int length;    /* 0x110 */
    char pad_114[0x1C];
} Format;                   /* 0x130 */
typedef struct Plugin {
    char pad_00[0x58];
    int (*getFormat)(struct Plugin *self, int index, Format *format); /* 0x58 */
} Plugin;
typedef struct Codec {
    char pad_00[0x1C];
    Plugin plugin;          /* 0x1C */
} Codec;
typedef struct Entry {
    int index;
    int unk_04;
} Entry;
typedef struct Sound {
    char pad_000[0x14];
    int format;             /* 0x014 */
    char pad_018[0xC];
    unsigned int length;    /* 0x024 */
    char pad_028[0x14];
    Codec *codec;           /* 0x03C */
    int channels;           /* 0x040 */
    int unk_044;
    float frequency;        /* 0x048 */
    char pad_04C[0x34];
    struct Sound **parts;   /* 0x080 */
    int shared;             /* 0x084 */
    char pad_088[0x10];
    Entry *sentence;        /* 0x098 */
    int sentenceCount;      /* 0x09C */
    struct Sound *source;   /* 0x0A0 */
    char pad_0A4[0x8C];
    Method *methods;        /* 0x130 */
} Sound;
typedef struct Real {
    char pad_00[0x14];
    Sound *sound;           /* 0x14 */
    char pad_18[0x30];
    int entry;              /* 0x48 */
    Method *methods;        /* 0x4C */
} Real;
typedef struct Channel {
    char pad_00[0x30];
    int realCount;
    Real *reals[16];
} Channel;

extern int func_001404C8(Channel *self, int search);
extern int func_00145190(Channel *self, int *value, int option);
extern int func_001522D0(unsigned int bytes, unsigned int *samples, int channels, int format);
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

static __inline__ int GetFormat(Codec *codec, int index, Format *format)
{
    return codec->plugin.getFormat(codec ? &codec->plugin : 0, index, format);
}

static __inline__ int GetLength(Sound *sound, unsigned int *length, unsigned int unit)
{
    return sound->methods[24].call((char *)sound + sound->methods[24].delta, length, unit);
}

int func_00142690(Channel *self, unsigned int position, unsigned int unit)
{
    Format format;
    int result;
    int n;

    if (!self->reals[0]) return 36;
    if (self->reals[0]->sound) {
        Sound *sound = self->reals[0]->sound->source;
        unsigned int length;

        if (unit == 0x10000 || unit == 0x20000 || unit == 0x40000 || unit == 0x100000) {
            unsigned int entry;
            unsigned int j;
            int index;

            if (!sound->sentence) return 37;
            if (unit == 0x100000) {
                if (position >= sound->sentenceCount) return 37;
                entry = position;
                position = 0;
                unit = 2;
            } else {
                result = func_00145190(self, (int *)&entry, 0x80000);
                if (result) return result;
            }
            index = sound->sentence[entry].index;
            if (unit == 0x10000) unit = 1;
            else if (unit == 0x20000) unit = 2;
            else if (unit == 0x40000) unit = 4;
            if (sound->shared) {
                GetFormat(sound->codec, index, &format);
                length = format.length;
                if (unit == 1) position = (unsigned int)((float)position / 1000.0f * format.frequency);
                else if (unit == 4) BytesToSamples(position, &position, format.channels, format.format);
                unit = 2;
            } else {
                result = GetLength(sound->parts[index], &length, unit);
                if (result) return result;
            }
            if (position >= length) return 37;
            for (j = 0; j < entry; j++) {
                if (sound->shared) {
                    GetFormat(sound->codec, sound->sentence[j].index, &format);
                    length = format.length;
                } else {
                    GetLength(sound->parts[sound->sentence[j].index], &length, unit);
                }
                position += length;
            }
        } else {
            result = GetLength(sound, &length, unit);
            if (result) return result;
            if (position >= length) return 37;
        }
        if (sound->parts && sound->sentence) {
            unsigned int start = 0;
            unsigned int samples = position;
            int i;

            if (unit == 1) samples = (unsigned int)((float)position / 1000.0f * sound->frequency);
            else if (unit == 4) func_001522D0(position, &samples, sound->channels, sound->format);
            for (i = 0; i < sound->sentenceCount; i++) {
                int index = sound->sentence[i].index;
                Sound *part = sound->parts[index];
                unsigned int partLength;

                if (!part) continue;
                if (sound->shared) {
                    result = GetFormat(sound->codec, index, &format);
                    if (result) return result;
                    partLength = format.length;
                } else {
                    partLength = part->length;
                }
                if (samples >= start && samples < start + partLength) {
                    int k;
                    for (k = 0; k < self->realCount; k++) self->reals[k]->entry = i;
                    break;
                }
                start += partLength;
            }
        }
    }
    for (n = 0; n < self->realCount; n++) {
        Real *real = self->reals[n];
        result = real->methods[22].call((char *)real + real->methods[22].delta, position, unit);
        if (result && result != 37) return result;
    }
    return func_001404C8(self, 1);
}
