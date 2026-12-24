/* func_0016F858 -- 1528 bytes.
 *
 * A function of the boot executable at 0x0016F858; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Fills a part of a stream's buffer with sound data. A stream made of a list
 * of parts reads them one after the other by calling itself with nested set,
 * and goes on with the next entry of the list when a part ends. Other streams
 * read from the source up to the end of the sound or of its loop; there the
 * position goes back to the start of the loop while loops are left, otherwise
 * the stream is marked as finished with the flag 8. What was not filled is
 * cleared. When read is given, *read starts at 0 and streams without such a
 * list store the amount read there. Returns 22 at the end of a nested part,
 * otherwise the last result kept from the routines it calls: 0, 22 for the end
 * of the data, or an error.
 * The original code tests the source for null when it passes the address of its part
 * at offset 0x1C, although it reads through it in the same call.
 * It also tests the new part for null after the search for the next entry, which
 * only ends without a part when the stream is finished.
 */

typedef struct Stream Stream;

typedef struct {
    char pad_000[0x110];
    unsigned int length;     /* 0x110 */
    char pad_114[0x1C];
} Description;

typedef struct {
    char pad_00[0x1C];
    char state[0x58];        /* 0x1C */
    int (*getDescription)(void *state, int part, Description *description); /* 0x74 */
    char pad_78[0x50];
    unsigned int flags;      /* 0xC8 */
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
    char pad_0A0[0xA4];
    Attached *attached;      /* 0x144 */
    Stream *sound;           /* 0x148 */
    unsigned int current;    /* 0x14C */
    int field_150;
    int loopCount;           /* 0x154 */
};

extern int func_0014EBA0(Stream *sound, unsigned int offset, unsigned int length, unsigned int *read);
extern int func_0014F0E8(Stream *sound, unsigned int offset, unsigned int length);
extern int func_00151BE8(Stream *self, int part, int immediate);
extern int func_00152598(Stream *self, int index, unsigned int position);
extern int func_0016FE50(Stream *self, unsigned int position, int unit);

static __inline__ void *GetState(Source *source)
{
    return source ? source->state : 0;
}

int func_0016F858(Stream *self, unsigned int offset, unsigned int length, unsigned int *read, int nested)
{
    Description description;
    unsigned int partRead;
    unsigned int soundRead;
    int result = 0;
    unsigned int total = 0;
    unsigned int remaining;
    unsigned int size;
    Stream *sound = self->sound;

    if (read) *read = 0;
    if (self->parent) sound = self->parent->sound;

    if (!(self->flags & 8)) {
        if (self->entries) {
            Stream *part = self->parts[self->entries[self->attached->entry].part];

            remaining = length;
            do {
                unsigned int end;

                if ((self->mode & 2) && self->loopCount) {
                    end = self->loopStart + self->loopLength - 1;
                } else if (sound->source->flags & 1) {
                    end = self->length - 1;
                } else {
                    end = 0xFFFFFFFF;
                }
                size = remaining;
                if (self->position > end) {
                    size = 0;
                } else if (self->position + remaining > end) {
                    size = end - self->position + 1;
                }
                result = func_0016F858(part, offset, size, &partRead, 1);
                if (result && result != 22) return result;
                total += partRead;
                remaining -= partRead;
                offset += partRead;
                self->position += partRead;
                if (self->position > end || result == 22) {
                    int finished = 0;

                    if (self->position > end) {
                        if ((self->mode & 2) && self->loopCount) {
                            func_0016FE50(self, self->loopStart, 2);
                            if (self->loopCount > 0) self->loopCount--;
                            part = self->parts[self->part];
                            continue;
                        }
                        self->position = self->length;
                        self->flags |= 8;
                        break;
                    }
                    while (1) {
                        int index;

                        self->attached->entry++;
                        if (self->attached->entry >= self->entryCount) {
                            if (!(self->mode & 2) || !self->loopCount) {
                                self->attached->entry = self->entryCount - 1;
                                self->position = self->length;
                                self->flags |= 8;
                                finished = 1;
                                break;
                            }
                            self->attached->entry = 0;
                            self->position = 0;
                        }
                        index = self->entries[self->attached->entry].part;
                        self->part = index;
                        part = self->parts[index];
                        if (self->shared) func_00151BE8(part, self->part, 1);
                        if (part) break;
                    }
                    if (finished) break;
                    if (part) {
                        sound->source = part->source;
                        if (self->source != sound->source) {
                            result = func_00152598(sound, -1, 0);
                        } else {
                            result = func_00152598(sound, self->part, 0);
                        }
                        part->position = 0;
                        part->flags &= ~8;
                    }
                }
            } while (remaining);
        } else {
            remaining = length;
            do {
                Stream *current = self;
                unsigned int partLength;
                unsigned int end;

                if (current->parts) {
                    current = current->parts[current->part];
                    if (!current) break;
                }
                if (self->shared) {
                    current->source->getDescription(GetState(current->source), self->part, &description);
                    partLength = description.length;
                } else {
                    partLength = current->length;
                }
                if ((self->mode & 2) && self->loopCount && !nested) {
                    end = current->loopStart + current->loopLength - 1;
                } else if (sound->source->flags & 1) {
                    end = partLength - 1;
                } else {
                    end = 0xFFFFFFFF;
                }
                if (offset + remaining > sound->length) {
                    size = sound->length - offset;
                } else {
                    size = remaining;
                }
                if (current->position > end) {
                    size = 0;
                } else if (current->position + size > end) {
                    size = end - current->position + 1;
                }
                result = func_0014EBA0(sound, offset, size, &soundRead);
                if (result) {
                    if (result != 22) return result;
                } else if (!soundRead && size) {
                    break;
                }
                offset += soundRead;
                if (offset >= sound->length) offset = 0;
                remaining -= soundRead;
                total += soundRead;
                current->current = current->position;
                current->position += soundRead;
                if (read) *read = total;
                if (current->position > end || result == 22) {
                    if (nested) return 22;
                    if ((self->mode & 2) && self->loopCount) {
                        current->position = self->loopStart;
                        if (self->length != 0xFFFFFFFF) {
                            result = func_00152598(sound, self->part, current->position);
                            if (result) return result;
                            current->position = sound->position;
                        }
                        if (self->loopCount > 0) self->loopCount--;
                    } else {
                        if (current != self) {
                            self->position = self->length;
                            self->flags |= 8;
                        }
                        current->flags |= 8;
                        current->position = partLength;
                        if (current->parent) current->parent->flags |= 8;
                        break;
                    }
                } else if (!soundRead) {
                    break;
                }
            } while (remaining);
        }
    }

    if (total < length) {
        unsigned int left = length - total;

        do {
            unsigned int piece;

            piece = sound->length - offset;
            if (offset + left <= sound->length) piece = left;
            func_0014F0E8(sound, offset, piece);
            offset += piece;
            if (offset >= sound->length) offset = 0;
            left -= piece;
        } while (left);
    }
    return result;
}
