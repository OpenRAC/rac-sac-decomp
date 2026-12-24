/* func_00172120 -- 756 bytes.
 *
 * A function of the boot executable at 0x00172120; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the kept position of a voice in the unit asked for: 1 for
 * milliseconds, 2 for samples and 4 for bytes. The units 0x10000, 0x20000 and
 * 0x40000 are the same ones counted from the start of the current part of a
 * sound made of a list of parts; 0x80000 gives the number of parts passed and
 * 0x100000 the index of the current one. The bit 0x10000000 of the unit is
 * ignored. Returns 37 without a sound, a place for the result or a list that
 * is needed, 25 for an unknown unit, otherwise 0. The original keeps the number of
 * parts passed and the index of the current part in two counters.
 */

struct Entry {
    int part;
    unsigned int length;
};

struct Sound {
    char pad_00[0x14];
    int format;                         /* 0x14 */
    char pad_18[0xC];
    unsigned int length;                /* 0x24 */
    char pad_28[0x18];
    int channels;                       /* 0x40 */
    int unk_44;
    float frequency;                    /* 0x48 */
    char pad_4C[0x34];
    struct Sound **parts;               /* 0x80 */
    char pad_84[0x14];
    struct Entry *entries;              /* 0x98 */
    int entryCount;                     /* 0x9C */
};

struct Voice {
    char pad_00[0x14];
    struct Sound *sound;                /* 0x14 */
    char pad_18[0x10];
    unsigned int position;              /* 0x28 */
};

extern int func_00152420(int format, int *bits);

static __inline__ int SamplesToBytes(unsigned int samples, unsigned int *bytes,
                                     int channels, int format)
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

int func_00172120(struct Voice *self, unsigned int *position, unsigned int unit)
{
    int inPart = 0;
    unsigned int samples;
    int i;
    int passed;

    if (!position) return 37;
    if (!self->sound) return 37;
    unit &= ~0x10000000;
    if (unit == 0x10000) {
        unit = 1;
        inPart = 1;
    } else if (unit == 0x20000) {
        unit = 2;
        inPart = 1;
    } else if (unit == 0x40000) {
        unit = 4;
        inPart = 1;
    } else if (unit == 0x80000 || unit == 0x100000) {
        inPart = 1;
    }
    if (inPart && !self->sound->entries) return 37;

    if (unit == 1 || unit == 2 || unit == 4 || unit == 0x80000 || unit == 0x100000) {
        samples = self->position;
        i = 0;
        passed = 0;
        if (inPart) {
            for (; i < self->sound->entryCount; i++) {
                struct Sound *part = self->sound->parts[self->sound->entries[i].part];

                if (part && samples >= part->length) {
                    samples -= part->length;
                    passed++;
                } else {
                    break;
                }
            }
        }
        if (unit == 0x80000) {
            *position = passed;
        } else if (unit == 0x100000) {
            *position = i;
        } else if (unit == 2) {
            *position = samples;
        } else if (unit == 4) {
            SamplesToBytes(samples, position, self->sound->channels, self->sound->format);
        } else if (unit == 1) {
            *position = (unsigned int)((float)samples / self->sound->frequency * 1000.0f);
        }
    } else {
        return 25;
    }
    return 0;
}
