/* func_001500F8 -- 1224 bytes.
 *
 * A function of the boot executable at 0x001500F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the object a list of entries to play in order, or all of them in
 * their own order when no list is passed. Every listed entry must exist, be of
 * the same kind as the object and share its format and channel count. The list
 * is kept with the length of each entry and the total length is updated. Runs
 * under the lock of the system; the result is 0 or an error code.
 * The original code tests the codec for null when it passes the address of its part
 * at offset 0x1C, although it has already read through it.
 */

typedef struct Lock {
    void *section;
    int entered;
} Lock;

typedef struct Format {
    char name[0x100];
    int format;            /* 0x100 */
    int channels;          /* 0x104 */
    char pad_108[8];
    unsigned int length;   /* 0x110 */
    char pad_114[0x1C];
} Format;                  /* 0x130 */

typedef struct Plugin {
    char pad_00[0x58];
    int (*getFormat)(struct Plugin *self, int index, Format *format); /* 0x58 */
} Plugin;

typedef struct Codec {
    char pad_00[0x1C];
    Plugin plugin;         /* 0x1C */
    char pad_78[0x50];
    unsigned int flags;    /* 0xC8 */
} Codec;

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;

typedef struct Entry {
    int index;
    unsigned int length;
} Entry;

typedef struct System {
    char pad_000[0xE30];
    void *section;         /* 0xE30 */
} System;

typedef struct Memory {
    int unk_00;
    void *pool;            /* 0x04 */
} Memory;

typedef struct Sound {
    char pad_000[0x14];
    int format;            /* 0x014 */
    unsigned int mode;     /* 0x018 */
    char pad_01C[8];
    unsigned int length;   /* 0x024 */
    char pad_028[4];
    unsigned int loopStart; /* 0x02C */
    unsigned int loopLength; /* 0x030 */
    char pad_034[4];
    unsigned int flags;    /* 0x038 */
    Codec *codec;          /* 0x03C */
    int channels;          /* 0x040 */
    char pad_044[0x3C];
    struct Sound **parts;  /* 0x080 */
    struct Sound *field_84; /* 0x084 */
    int partCount;         /* 0x088 */
    char pad_08C[0xC];
    Entry *list;           /* 0x098 */
    int listCount;         /* 0x09C */
    char pad_0A0[0x54];
    System *system;        /* 0x0F4 */
    char pad_0F8[0x38];
    Method *methods;       /* 0x130 */
    char pad_134[0x14];
    struct Sound *sample;  /* 0x148 */
} Sound;

extern Memory *D_001B7E50;
extern const char D_002011D0[];

extern void func_00138FD8(void *pool, void *block, const char *file, int line, int arg);
extern void *func_00139130(void *pool, int size, const char *file, int line, int arg);
extern void func_00152510(Lock *lock);
extern void func_00152540(Lock *lock);

static __inline__ int IsStream(Sound *self)
{
    Method *method = &self->methods[3];
    return method->call((char *)self + method->delta);
}

static __inline__ void Release(Lock *lock)
{
    if (lock->entered) func_00152540(lock);
}

int func_001500F8(Sound *self, int *list, int count)
{
    Lock lock;
    Format format;
    int i;

    lock.section = self->system->section;
    lock.entered = 0;
    func_00152510(&lock);

    if (!self->partCount || (list && !count)) {
        Release(&lock);
        return 37;
    }
    if (!(self->mode & 0x40) && !IsStream(self)) {
        Release(&lock);
        return 50;
    }
    if (list) {
        if (!IsStream(self)) {
            self->format = 0;
            self->channels = 0;
        }
        for (i = 0; i < count; i++) {
            Sound *part;

            if (list[i] < 0 || list[i] >= self->partCount) {
                Release(&lock);
                return 37;
            }
            part = self->parts[list[i]];
            if (part) {
                if (IsStream(part) != IsStream(self) || (part->mode & 0x200) != (self->mode & 0x200)) {
                    Release(&lock);
                    return 73;
                }
                if (self->field_84) {
                    self->codec->plugin.getFormat(self->codec ? &self->codec->plugin : 0, list[i], &format);
                    if (!self->format && !self->channels) {
                        self->format = format.format;
                        self->channels = format.channels;
                    } else if (self->format != format.format || self->channels != format.channels) {
                        Release(&lock);
                        return 25;
                    }
                } else {
                    if (!self->format && !self->channels) {
                        self->format = part->format;
                        self->channels = part->channels;
                    } else if (self->format != part->format || self->channels != part->channels) {
                        Release(&lock);
                        return 25;
                    }
                }
                if (!(part->mode & 0x40) && !IsStream(part)) {
                    Release(&lock);
                    return 50;
                }
            }
        }
    }

    if (self->list) {
        func_00138FD8(D_001B7E50->pool, self->list, D_002011D0, 1942, 0);
        self->list = 0;
    }
    self->listCount = count;
    if (count) {
        self->list = func_00139130(D_001B7E50->pool, count * sizeof(Entry), D_002011D0, 1950, 0);
        if (!self->list) {
            Release(&lock);
            return 43;
        }
        if (!self->codec || !(self->codec->flags & 0x10)) self->length = 0;
        for (i = 0; i < self->listCount; i++) {
            if (list) self->list[i].index = list[i];
            else self->list[i].index = i;
            if (self->parts[self->list[i].index]) {
                if (self->field_84) {
                    self->codec->plugin.getFormat(self->codec ? &self->codec->plugin : 0, self->list[i].index, &format);
                    self->list[i].length = format.length;
                } else {
                    self->list[i].length = self->parts[self->list[i].index]->length;
                }
                if (!self->codec || !(self->codec->flags & 0x10)) self->length += self->list[i].length;
            } else {
                self->list[i].length = 0;
            }
        }
    }
    if (!self->codec || !(self->codec->flags & 0x10)) {
        self->loopStart = 0;
        self->loopLength = self->length;
    }
    if (IsStream(self) && self->list && self->parts[self->list[0].index]) {
        self->sample->codec = self->parts[self->list[0].index]->codec;
        self->flags |= 0x10;
    }
    Release(&lock);
    return 0;
}
