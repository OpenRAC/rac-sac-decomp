/* func_00166290 -- 1568 bytes.
 *
 * Describes one entry of the object: the name, the format, the channels, the
 * frequency, the lengths, the loop, the size of one sample for all channels,
 * the mode flags and the speaker layout. With flag 2 all entries share one
 * header and only their lengths come from the table at 0x13C. Format 8 gets
 * the largest block that fits in 16 KB. Returns 0, or 25 for a format that is
 * not supported.
 *
 * For format 8 the block size is set to 0 although it was just found to be 0;
 * the retail code does this too.
 *
 * Reconstructed form, two equal cases: the formats 9 and 10 are two cases with the
 * same statements. The compiler joins the two bodies after it has given out the
 * registers, so the retail code holds the statements once. The registers show that
 * there were two: in both halves the retail code loads the number of samples, 1, into
 * a saved register in front of the tests of the format. With one common body the
 * compiler loads it only at the store, and the function needs one saved register less.
 *
 * Reconstructed form, checks with an empty body: after the arrangement of the
 * speakers two checks compare the length in bytes with the number of samples and the
 * arrangement with the number of channels (in both halves); for an entry with a
 * header of its own two more checks compare the loop with the length of the sound,
 * one before and one after the mode flags are stored. The compiler removes all of
 * them, so the retail code has no instruction for them. They show in the registers:
 * the arrangement is in $a1 in the first half and in $a3 in the second, although $v1
 * is free, and in the second half the mode flags are in $a3 and the table of the
 * entries in $a2. Without the checks the arrangement is in $v1, and the mode flags
 * and the table change places.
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

struct Entry {
    unsigned short size;        /* 0x00 */
    char name[0x1E];            /* 0x02 */
    unsigned int length;        /* 0x20 */
    unsigned int lengthBytes;   /* 0x24 */
    int loopStart;              /* 0x28 */
    int loopEnd;                /* 0x2C */
    unsigned int mode;          /* 0x30 */
    int frequency;              /* 0x34 */
    char pad_38[6];
    unsigned short channels;    /* 0x3E */
};

struct Length {
    unsigned int length;        /* 0x0 */
    unsigned int lengthBytes;   /* 0x4 */
};

extern "C" {
extern int func_00152420(int format, int *bits);
extern char *func_00153328(char *to, const char *from, int count);
extern void *func_001848AC(void *to, int value, unsigned int size);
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

struct Codec {
    char pad_000[0x11C];
    unsigned int flags;         /* 0x11C */
    char pad_120[0x18];
    Entry **entries;            /* 0x138 */
    Length **lengths;           /* 0x13C */
    Entry *common;              /* 0x140 */
    char pad_144[0x10];
    void *decoder;              /* 0x154 */
};

extern "C" int func_00166290(Codec *self, int index, Description *description)
{
    func_001848AC(description, 0, sizeof(Description));
    if (self->flags & 2) {
        unsigned int mode;
        unsigned int layout;            /* how the channels are arranged */

        if (self->common->mode & 0x81000) {
            mode = 0x20;
            if (self->common->mode & 0x80000) mode |= 0x8;
            if (self->common->mode & 0x1000) mode |= 0x10;
        } else {
            mode = 0x40;
            if (self->common->mode & 0x2000) mode |= 0x8;
            if (self->common->mode & 0x100000) mode |= 0x10;
        }
        description->mode = mode;
        func_00153328(description->name, self->common->name, 256);
        description->channels = self->common->channels;
        description->frequency = self->common->frequency;
        if (self->common->mode & 0x8) {
            description->format = 1;
        } else if (self->common->mode & 0x10) {
            description->format = 2;
        } else if (self->common->mode & 0x200000) {
            description->format = 5;
        } else if (self->common->mode & 0x400000) {
            return 25;
        } else if (self->common->mode & 0x800000) {
            if (self->decoder) {
                description->format = 2;
                description->blockAlign = description->channels * 56;
            } else {
                description->format = 8;
            }
        }
        if (!description->blockAlign) {
            if (description->format == 8) {
                description->blockAlign = 0;
                do {
                    description->blockAlign += description->channels * 16;
                } while (description->blockAlign <= 16384);
                description->blockAlign -= description->channels * 16;
            } else {
                BytesFromSamples(1, &description->blockAlign, description->channels, description->format);
            }
        }
        if (index) {
            description->lengthBytes = self->lengths[index]->lengthBytes;
            description->length = self->lengths[index]->length;
        } else {
            description->length = self->common->length;
            description->lengthBytes = self->common->lengthBytes;
        }
        layout = self->common->mode & 0x10C00;
        if (layout == 0x400) {
            description->speakers = 0x10000000;
        } else if (layout == 0x800) {
            description->speakers = 0x20000000;
        } else if (layout == 0x10000) {
            description->speakers = 0x40000000;
        }
        if ((self->common->channels == 1 && self->common->lengthBytes < self->common->length)
                || (self->common->channels == 2 && self->common->lengthBytes < self->common->length * 2)) {
        }
        if ((layout && self->common->channels == 1) || (layout == 0x800 && self->common->channels & 1)) {
        }
    } else {
        unsigned int mode;
        unsigned int layout;            /* how the channels are arranged */

        if (self->entries[index]->mode & 0x81000) {
            mode = 0x20;
            if (self->entries[index]->mode & 0x80000) mode |= 0x8;
            if (self->entries[index]->mode & 0x1000) mode |= 0x10;
        } else {
            mode = 0x40;
            if (self->entries[index]->mode & 0x2000) mode |= 0x8;
            if (self->entries[index]->mode & 0x100000) mode |= 0x10;
        }
        if (self->entries[index]->mode & 0x2) {
            mode |= 0x2;
        } else if (self->entries[index]->mode & 0x4) {
            mode |= 0x4;
        }
        if ((((self->entries[index]->loopEnd - self->entries[index]->loopStart) * self->entries[index]->channels
                        > self->entries[index]->lengthBytes && self->entries[index]->mode & 0x8)
                || self->entries[index]->loopEnd > self->entries[index]->length) && mode & 0x6) {
        }
        description->mode = mode;
        if (((mode & 0x2 || mode & 0x4) && self->entries[index]->loopStart > self->entries[index]->loopEnd)
                || self->entries[index]->loopEnd > self->entries[index]->length) {
        }
        func_00153328(description->name, self->entries[index]->name, 256);
        description->channels = self->entries[index]->channels;
        description->frequency = self->entries[index]->frequency;
        description->length = self->entries[index]->length;
        description->loopStart = self->entries[index]->loopStart;
        description->loopEnd = self->entries[index]->loopEnd;
        description->lengthBytes = self->entries[index]->lengthBytes;
        if (self->entries[index]->mode & 0x8) {
            description->format = 1;
        } else if (self->entries[index]->mode & 0x10) {
            description->format = 2;
        } else if (self->entries[index]->mode & 0x200000) {
            description->format = 5;
        } else if (self->entries[index]->mode & 0x400000) {
            return 25;
        } else if (self->entries[index]->mode & 0x800000) {
            if (self->decoder) {
                description->format = 2;
                description->blockAlign = description->channels * 56;
            } else {
                description->format = 8;
            }
        }
        if (!description->blockAlign) {
            if (description->format == 8) {
                description->blockAlign = 0;
                do {
                    description->blockAlign += description->channels * 16;
                } while (description->blockAlign <= 16384);
                description->blockAlign -= description->channels * 16;
            } else {
                BytesFromSamples(1, &description->blockAlign, description->channels, description->format);
            }
        }
        layout = self->entries[index]->mode & 0x10C00;
        if (layout == 0x400) {
            description->speakers = 0x10000000;
        } else if (layout == 0x800) {
            description->speakers = 0x20000000;
        } else if (layout == 0x10000) {
            description->speakers = 0x40000000;
        }
        if ((self->entries[index]->channels == 1 && self->entries[index]->lengthBytes < self->entries[index]->length)
                || (self->entries[index]->channels == 2 && self->entries[index]->lengthBytes < self->entries[index]->length * 2)) {
        }
        if ((layout && self->entries[index]->channels == 1) || (layout == 0x800 && self->entries[index]->channels & 1)) {
        }
    }
    if (!description->speakers) {
        if (description->channels == 4) {
            description->speakers = 0x33;
        } else if (description->channels == 6) {
            description->speakers = 0x3F;
        }
    }
    return 0;
}
