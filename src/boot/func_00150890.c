/* func_00150890 -- 840 bytes.
 *
 * A function of the boot executable at 0x00150890; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads data of the object into a buffer in blocks of about 16 KB, either
 * straight from its file or through its codec, until the wanted size is
 * reached or an error comes. Code 22 ends the loop after the data that came
 * with it. A callback sees every block and the position of the object advances.
 * Takes the lock when called from another thread than the system's own.
 * The original code tests the codec again after the early return, tests it for null
 * when it passes the address of its part at offset 0x1C, and keeps the bytes read
 * both as the offset and as the total.
 */

typedef struct Lock {
    void *section;
    int entered;
} Lock;

typedef struct Format {
    char name[0x100];
    int format;            /* 0x100 */
    int channels;          /* 0x104 */
    char pad_108[0xC];
    unsigned int blockSize; /* 0x114 */
    char pad_118[0x18];
} Format;                  /* 0x130 */

typedef struct Plugin {
    char pad_00[0x58];
    int (*getFormat)(struct Plugin *self, int index, Format *format); /* 0x58 */
} Plugin;

typedef struct Codec {
    char pad_00[0x1C];
    Plugin plugin;         /* 0x1C */
    char pad_78[0x4C];
    int index;             /* 0xC4 */
    char pad_C8[4];
    unsigned int blockSize; /* 0xCC */
    char pad_D0[0x2C];
    void *file;            /* 0xFC */
} Codec;

typedef struct System {
    char pad_000[0x18];
    int thread;            /* 0x018 */
    char pad_01C[0x93C];
    void *section;         /* 0x958 */
} System;

typedef struct Sound {
    char pad_000[0x14];
    int format;            /* 0x014 */
    unsigned int mode;     /* 0x018 */
    char pad_01C[4];
    unsigned int position; /* 0x020 */
    unsigned int length;   /* 0x024 */
    char pad_028[0x10];
    unsigned int flags;    /* 0x038 */
    Codec *codec;          /* 0x03C */
    int channels;          /* 0x040 */
    char pad_044[0xB0];
    System *system;        /* 0x0F4 */
    char pad_0F8[0x2C];
    void (*onRead)(void *object, void *data, unsigned int size); /* 0x124 */
    char pad_128[4];
    void *onReadObject;    /* 0x12C */
} Sound;

extern int func_00149F08(int *thread);
extern int func_0014A258(void *section);
extern int func_00152420(int format, int *bits);
extern int func_001522D0(unsigned int bytes, unsigned int *samples, int channels, int format);
extern void func_00152540(Lock *lock);
extern int func_001630D0(Codec *codec, void *data, unsigned int size, unsigned int *got);
extern int func_001682C0(void *file, void *data, int size, unsigned int count, unsigned int *got);

static __inline__ void Enter(Lock *lock)
{
    func_0014A258(lock->section);
    lock->entered = 1;
}

static __inline__ void Release(Lock *lock)
{
    if (lock->entered) func_00152540(lock);
}

static __inline__ int GetFormat(Codec *codec, int index, Format *format)
{
    return codec->plugin.getFormat(codec ? &codec->plugin : 0, index, format);
}

int func_00150890(Sound *self, char *buffer, unsigned int size, unsigned int *read)
{
    Format format;
    Lock lock;
    int bits;
    int thread;
    unsigned int got;
    unsigned int samples = 0;
    unsigned int offset, total, block, chunk, divisor;
    int result;

    lock.section = self->system->section;
    lock.entered = 0;

    if (!self->codec) return 67;
    if (!buffer) return 37;

    result = func_00152420(self->format, &bits);
    if (result) {
        Release(&lock);
        return result;
    }
    if (!self->codec || !self->codec->file) {
        Release(&lock);
        return 79;
    }
    func_00149F08(&thread);
    if (thread != self->system->thread) {
        self->flags |= 3;
        Enter(&lock);
    }
    result = GetFormat(self->codec, self->codec->index, &format);
    if (result) {
        self->flags &= ~1;
        Release(&lock);
        return result;
    }

    offset = 0;
    total = 0;
    divisor = 1;
    if (self->channels != format.channels && self->channels == 1) divisor = format.channels;

    chunk = 16384;
    block = 1;
    if (self->mode & 0x80) {
        if (self->codec->blockSize) block = self->codec->blockSize;
    } else {
        if (format.blockSize) block = format.blockSize;
    }
    chunk = chunk / block * block;
    if (!chunk) chunk = block;

    while (size) {
        char *data = buffer + offset;
        unsigned int part = chunk / divisor;
        unsigned int wanted = part < size ? part : size;
        unsigned int done;

        got = 0;
        if (self->mode & 0x200) {
            result = func_001682C0(self->codec->file, data, 1, wanted, &got);
            if (result && result != 22) {
                self->flags &= ~1;
                Release(&lock);
                return result;
            }
        } else {
            result = func_001630D0(self->codec, data, wanted, &got);
            if (result && result != 22) {
                self->flags &= ~1;
                Release(&lock);
                return result;
            }
        }
        if (self->onRead && got) self->onRead(self->onReadObject, data, got);

        done = got / divisor;
        if (result == 22) size = done;
        size -= done;
        offset += done;
        total += done;
        func_001522D0(done, &samples, self->channels, self->format);
        self->position += samples;
        if (self->position > self->length) self->position = self->length;
    }

    if (read) *read = total;
    self->flags &= ~1;
    Release(&lock);
    return result;
}
