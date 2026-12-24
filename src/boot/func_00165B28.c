/* func_00165B28 -- 864 bytes.
 *
 * A function of the boot executable at 0x00165B28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the object to a position of one of its entries, if flag 1 of its file
 * is set; without the flag it does nothing. Unit 8 is a position in bytes.
 * Entries of format 2 with flag 0x800000 are left to the decoder at 0x154,
 * which gets the start offset, the file and the description of the entry. For
 * the others the position in samples is converted to bytes. Returns 0, 37 for
 * a wrong entry number or the error of the seek.
 */

typedef struct File {
    char pad_000[0x184];
    unsigned int flags;         /* 0x184 */
} File;

typedef struct Description {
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
} Description;                  /* 0x128 */

typedef struct Entry {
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
} Entry;

typedef struct Codec {
    char pad_000[0x1C];
    int count;                  /* 0x01C */
    char pad_020[0x20];
    Description *description;   /* 0x040 */
    char pad_044[0x74];
    int dataOffset;             /* 0x0B8 */
    char pad_0BC[0x40];
    File *file;                 /* 0x0FC */
    char pad_100[0x1C];
    unsigned int flags;         /* 0x11C */
    char pad_120[0x18];
    Entry **entries;            /* 0x138 */
    char pad_13C[4];
    Entry *common;              /* 0x140 */
    unsigned int *offsets;      /* 0x144 */
    int current;                /* 0x148 */
    char pad_14C[8];
    struct Codec *decoder;      /* 0x154 */
} Codec;

extern int func_00152420(int format, int *bits);
extern int func_00166290(Codec *self, int index, Description *description);
extern int func_00167408(Codec *self, int subsound, unsigned int position, unsigned int unit);
extern int func_00168900(File *file, int offset, unsigned int origin);

/* Converts a number of samples to a number of bytes for all channels. */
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

int func_00165B28(Codec *self, int index, unsigned int position, unsigned int unit)
{
    Description description;
    unsigned int offset;
    unsigned int mode;
    int result = 0;

    if (index < 0 || (self->count && index >= self->count)) return 37;
    if (self->file->flags & 1) {
        offset = 0;
        if (index != self->current) self->current = index;
        func_00166290(self, self->current, &description);
        if (self->flags & 2) {
            mode = self->common->mode;
        } else {
            mode = self->entries[self->current]->mode;
        }
        if (unit == 8) {
            offset = self->offsets[self->current] + position;
            result = func_00168900(self->file, offset, 0);
            if (result) return result;
        } else if ((mode & 0x800000) && description.format == 2) {
            self->decoder->dataOffset = self->offsets[self->current];
            self->decoder->file = self->file;
            *self->decoder->description = description;
            result = func_00167408(self->decoder, index, position, unit);
            if (result) return result;
        } else {
            result = SamplesToBytes(position, &offset, description.channels, description.format);
            if (result) return result;
            offset += self->offsets[self->current];
            result = func_00168900(self->file, offset, 0);
            if (result) return result;
        }
    }
    return result;
}
