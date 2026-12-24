/* func_0016BCE0 -- 392 bytes.
 *
 * A function of the boot executable at 0x0016BCE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a sample of an output object, or takes the one already stored at the
 * result address, and fills it from a description: format, channels, rate,
 * length and mode. Its data is allocated in the pool of sound memory; with bit
 * 0x80 of the mode it also gets a lock. Without a description only the sample
 * is stored. Returns 0, 37 without a place for the result, 43 without memory,
 * 25 for a format other than 0 and 8, or the error of a called function.
 * The retail code tests a new sample for null before constructing it and again
 * afterwards, and so does this.
 */

typedef struct Group Group;

typedef struct Pool {
    char pad_000[0x14C];
    int blockSize;              /* 0x14C */
} Pool;

typedef struct System {
    char pad_000[0x10];
    int unk_10;                 /* 0x010 */
    char pad_014[0x894];
    int unk_8A8;          /* 0x8A8 */
    int unk_8AC;          /* 0x8AC */
    int unk_8B0;          /* 0x8B0 */
    int unk_8B4;          /* 0x8B4 */
} System;

typedef struct Voice {
    int unk_00;
    unsigned int flags;         /* 0x04 */
    char pad_08[0x28];
} __attribute__((packed)) Voice;

typedef struct Output {
    char pad_000[0x28];
    Group *group;               /* 0x028 */
    char pad_02C[0x8];
    System *system;             /* 0x034 */
    Group *ownGroup;            /* 0x038 */
    char pad_03C[0xBC];
    int unk_F8;                 /* 0x0F8 */
    int unk_FC;                 /* 0x0FC */
    int unk_100;                /* 0x100 */
    int unk_104;                /* 0x104 */
    Pool pool;                  /* 0x108 */
    void *blocks[4];            /* 0x258 */
    unsigned int buffers[4];    /* 0x268 */
    void *blocks2[4];         /* 0x278 */
    unsigned int buffers2[4]; /* 0x288 */
    void *locks[4];             /* 0x298 */
    int ready[4];               /* 0x2A8 */
    void *semaphore;            /* 0x2B8 */
    void *voiceBlock;        /* 0x2BC */
    unsigned int voiceBuffer;     /* 0x2C0 */
    int positions[64];          /* 0x2C4 */
    Voice voices[48];           /* 0x3C4 */
    int unk_CC4;               /* 0xCC4 */
    int unk_CC8;               /* 0xCC8 */
} Output;

typedef struct Globals {
    int unk_00;
    void *pool;             /* 0x04 */
} Globals;

typedef struct Block {
    char pad_00[0x8];
    int index;                  /* 0x08 */
} Block;

typedef struct SampleInfo {
    char pad_000[0x100];
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    int rate;                   /* 0x108 */
    char pad_10C[0x4];
    unsigned int length;        /* 0x110 */
    char pad_114[0xC];
    unsigned int mode;          /* 0x120 */
} SampleInfo;

typedef struct Sample {
    char pad_000[0x14];
    int format;                 /* 0x014 */
    unsigned int mode;          /* 0x018 */
    char pad_01C[0x8];
    unsigned int length;        /* 0x024 */
    unsigned int byteCount;     /* 0x028 */
    char pad_02C[0x14];
    int channels;               /* 0x040 */
    char pad_044[0x4];
    float rate;                 /* 0x048 */
    char pad_04C[0x9C];
    int unk_E8;                 /* 0x0E8 */
    char pad_0EC[0x8];
    System *system;             /* 0x0F4 */
    char pad_0F8[0x4C];
    Block *block;               /* 0x144 */
    int address;                /* 0x148 */
    char pad_14C[0x4];
    Output *output;             /* 0x150 */
    void *lock;                 /* 0x154 */
} Sample;

extern Globals *D_001B7E50;
extern const char D_00202330[];
extern Block *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern int func_0014A108(void **lock, int useStatic);
extern int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format);
extern Sample *func_0016DD50(Sample *sample);

int func_0016BCE0(Output *self, unsigned int mode, SampleInfo *info, Sample **result)
{
    Sample *sample;
    unsigned int byteCount;
    int error;

    if (!result) return 37;
    if (*result) {
        sample = *result;
    } else {
        sample = func_00139130(D_001B7E50->pool, sizeof(Sample), D_00202330, 1157, 0);
        if (sample) sample = func_0016DD50(sample);
        if (!sample) return 43;
    }
    if (!info) {
        *result = sample;
        return 0;
    }
    if (info->format != 8 && info->format != 0) return 25;
    sample->format = info->format;
    sample->channels = info->channels;
    sample->rate = info->rate;
    sample->length = info->length;
    sample->mode = info->mode | mode;
    sample->system = self->system;
    sample->output = self;
    sample->unk_E8 = 0;
    error = func_00152170(info->length, &byteCount, sample->channels, sample->format);
    if (error) return error;
    if (mode & 0x80) {
        error = func_0014A108(&sample->lock, 0);
        if (error) return error;
    }
    sample->byteCount = byteCount;
    sample->block = func_00138058(&self->pool, byteCount, D_00202330, 1209, 0, 0);
    if (!sample->block) return 43;
    sample->address = sample->block->index * self->pool.blockSize;
    *result = sample;
    return 0;
}
