/* func_0016FE50 -- 760 bytes.
 *
 * A function of the boot executable at 0x0016FE50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves a stream to a position given in a unit. In unit 2 a position past the
 * end is refused with 37. A stream made of a list of parts looks for the part
 * that holds the position and goes on with that part; one with a current part
 * hands the call to it; otherwise the source is reset and asked to seek. The
 * callback at 0x128 of the attached sound is told, and the position is kept
 * in units 1, 2 and 4, else 0. A source that cannot seek accepts only
 * position 0 and returns 20 for others. The retail code tests the list of
 * parts again inside the loop, where it is already known to be set, and so
 * does this.
 */

typedef struct Stream Stream;

typedef struct {
    char pad_00[0x184];
    unsigned int flags; /* 0x184 */
} File;

typedef struct {
    char pad_00[0x1C];
    int state[31];       /* 0x1C */
    int (*reset)(int *); /* 0x98 */
    char pad_9C[0x3C];
    void *buffer;        /* 0xD8 */
    char pad_DC[8];
    unsigned int size;   /* 0xE4 */
    unsigned int filled; /* 0xE8 */
    char pad_EC[0x10];
    File *file;          /* 0xFC */
} Source;

typedef struct {
    int part;
    unsigned int length;
} Entry;

typedef struct {
    char pad_00[0x48];
    int entry; /* 0x48 */
} Attached;

struct Stream {
    char pad_000[0x18];
    unsigned int mode;       /* 0x018 */
    int field_1C;
    unsigned int position;   /* 0x020 */
    unsigned int length;     /* 0x024 */
    int field_28;
    unsigned int loopStart;  /* 0x02C */
    unsigned int loopLength; /* 0x030 */
    int field_34;
    unsigned int flags;      /* 0x038 */
    Source *source;          /* 0x03C */
    char pad_040[0x40];
    Stream **parts;          /* 0x080 */
    Stream *shared;          /* 0x084 */
    int partCount;           /* 0x088 */
    int field_8C;
    Stream *parent;          /* 0x090 */
    int part;                /* 0x094 */
    Entry *entries;          /* 0x098 */
    int entryCount;          /* 0x09C */
    char pad_0A0[0x88];
    int (*callback)(Stream *self, int part, unsigned int position, int unit); /* 0x128 */
    char pad_12C[0x18];
    Attached *attached;      /* 0x144 */
    Stream *sound;           /* 0x148 */
    unsigned int current;    /* 0x14C */
};

extern int func_00151BE8(Stream *self, int part, int immediate);
extern int func_00163250(Source *source, int part, unsigned int position, int unit);
extern void *func_001848AC(void *to, int value, unsigned int size);

int func_0016FE50(Stream *self, unsigned int position, int unit)
{
    int result = 0;
    int seekable = 1;

    if (unit == 2) {
        unsigned int end;

        if (self->mode & 1) {
            end = self->length - 1;
        } else {
            end = self->loopStart + self->loopLength - 1;
        }
        if (position > end) {
            return 37;
        }
    }

    if (self->source->file) {
        seekable = self->source->file->flags & 1;
    }
    self->flags &= ~0x48;
    if (self->parent) {
        self->parent->flags &= ~0x48;
    }

    if (seekable) {
        if (self->parts && self->entries && unit == 2) {
            unsigned int start = 0;
            int i;

            for (i = 0; i < self->entryCount; i++) {
                Stream *part = self->parts[self->entries[i].part];

                if (part) {
                    if (!self->entries) {
                        return 37;
                    }
                    if (position >= start && position < start + self->entries[i].length) {
                        self->attached->entry = i;
                        self->part = self->entries[i].part;
                        if (self->shared) {
                            func_00151BE8(part, self->part, 1);
                        } else {
                            part->part = self->part;
                            self->sound->source = part->source;
                        }
                        func_0016FE50(part, position - start, unit);
                        break;
                    }
                    start += self->entries[i].length;
                }
            }
        } else if (self->parts && unit == 2) {
            Stream *part = self->parts[self->part];

            if (part) {
                result = func_0016FE50(part, position, 2);
            }
        } else {
            Source *source = self->source;
            int part;

            source->filled = 0;
            if (source->buffer) {
                func_001848AC(source->buffer, 0, source->size);
            }
            if (source->reset) {
                source->reset(source->state);
            }
            if ((self->parent && self->parent->partCount) || self->partCount) {
                part = self->part;
            } else {
                part = 0;
            }
            result = func_00163250(self->source, part, position, unit);
            if (result) {
                return result;
            }
            if (self->parent) {
                self->parent->part = self->part;
            }
        }

        if (self->sound && self->sound->callback) {
            self->sound->callback(self, self->part, position, unit);
        }
        if (unit != 1 && unit != 2 && unit != 4) {
            position = 0;
        }
        self->position = position;
        self->current = position;
    } else if (self->current || position) {
        return 20;
    }
    return result;
}
