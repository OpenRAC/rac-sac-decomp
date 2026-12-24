/* func_00154BD0 -- 1492 bytes.
 *
 * A function of the boot executable at 0x00154BD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a sound from a description and stores it through the last argument.
 * The mode flags are completed from the description and made consistent; a
 * mode that ends up with the flag 0x40 gives error 50. When the output cannot
 * take all the channels in one sound, a parent sound is made with one part of
 * one channel for each of them. The output makes each sound; its name, rate,
 * length and default values are then filled in, and its method 43 is
 * called with a start and an end.
 * Returns 0 or an error code: 37 without a place for the result, 43 without a
 * length or without memory, 76 for too many channels.
 * As in the original instructions, the output is tested for null before each of
 * its functions is called although it was used before, and above 16 channels
 * without the function at 0xA4 the count is compared with 1 again.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Description {
    char name[0x100];
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    int rate;                   /* 0x108 */
    int unk_10C;
    unsigned int length;        /* 0x110 */
    int unk_114;
    int rangeStart;             /* 0x118 */
    int rangeEnd;               /* 0x11C */
    unsigned int mode;          /* 0x120 */
    int unk_124;
} Description;                  /* 0x128 */
typedef struct System System;
typedef struct Sound Sound;
struct Sound {
    char pad_000[0x10];
    int type;                   /* 0x010 */
    int format;                 /* 0x014 */
    unsigned int mode;          /* 0x018 */
    char *name;                 /* 0x01C */
    char pad_020[4];
    unsigned int length;        /* 0x024 */
    char pad_028[4];
    int unk_2C;
    unsigned int unk_30;
    char pad_034[8];
    int unk_3C;
    int channels;               /* 0x040 */
    char pad_044[4];
    float rate;                 /* 0x048 */
    char pad_04C[8];
    int unk_54;
    char pad_058[0xC];
    float unk_64;               /* 0x064 */
    float unk_68;               /* 0x068 */
    char pad_06C[0x34];
    Sound *parent;              /* 0x0A0 */
    int partCount;              /* 0x0A4 */
    Sound *parts[16];           /* 0x0A8 */
    char pad_0E8[0xC];
    System *system;             /* 0x0F4 */
    char pad_0F8[0x38];
    Method *methods;            /* 0x130 */
    char pad_134[4];
    void *buffer;               /* 0x138 */
    char pad_13C[8];
};                              /* 0x144 */
typedef struct OutputState {
    int unk_00;
} OutputState;
typedef struct Output {
    char pad_00[0x1C];
    OutputState state;          /* 0x1C */
    char pad_20[0x84];
    int (*getMaxChannels)(OutputState *state, unsigned int mode, int format); /* 0xA4 */
    char pad_A8[0x1C];
    int (*createSound)(OutputState *state, unsigned int mode, Description *description, Sound **sound); /* 0xC4 */
} Output;
struct System {
    char pad_000[0x4F0];
    Output *output;             /* 0x4F0 */
    char pad_4F4[0x208];
    float unk_6FC;              /* 0x6FC */
    char pad_700[0x1BC];
    int soundCreated;           /* 0x8BC */
    char pad_8C0[0x8C];
    char bufferPool[0x10];      /* 0x94C */
};
typedef struct GlobalState {
    int unk_00;
    void *pool;                 /* 0x04 */
} GlobalState;

extern GlobalState *D_001B7E50;
extern const char D_002015A0[];
extern const char D_002015C0[];

extern void *func_00138A68(void *pool, int size, const char *file, int line);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern char *func_001532E8(char *to, const char *from);
extern int func_0015B920(System *self, int *countA, int *countB, int *countC);
extern Sound *func_0016F268(void *memory);

int func_00154BD0(System *self, unsigned int mode, const Description *description, Sound **out)
{
    Sound *sound = 0;
    Output *output;
    int channels;
    int count;
    int rangeStart;
    int rangeEnd;
    int i;

    if (!out) return 37;
    if (description->length == 0xFFFFFFFF) return 43;
    if (!(mode & 0x60)) {
        int countA;
        int countB;

        mode |= description->mode & 0x78;
        if (description->format != 8) mode |= 0x40;
        func_0015B920(self, &countA, &countB, 0);
        if (mode & 0x20) {
            if (!((mode & 0x10) ? countB : countA)) {
                mode &= 0xFFFFFFDF;
                mode |= 0x40;
            }
        }
    }
    if (mode & 0x40) return 50;
    mode |= 0x20;
    output = self->output;
    if (!(mode & 0x18)) mode |= description->mode & 0x18;
    if (mode & 0x10) mode &= 0xFFFFFFF7;
    else mode |= 8;
    if (!(mode & 7)) mode |= description->mode & 7;
    if (mode & 2) {
        mode &= 0xFFFFFFFE;
        mode &= 0xFFFFFFFB;
        mode |= 2;
    } else if (mode & 4) {
        mode &= 0xFFFFFFFE;
        mode |= 4;
    } else {
        mode |= 1;
    }
    if (description->mode & 0x200) {
        mode |= 0x200;
        mode &= 0xFFFFFEFF;
    }
    channels = description->channels;
    if (channels > 16 &&
        (output->getMaxChannels
             ? output->getMaxChannels(output ? &output->state : 0, mode, description->format) < channels
             : channels > 1)) {
        return 76;
    }
    if (channels > 1 &&
        (!output->getMaxChannels ||
         output->getMaxChannels(output ? &output->state : 0, mode, description->format) < channels)) {
        count = channels;
        if (!*out) {
            sound = func_00139130(D_001B7E50->pool, sizeof(Sound), D_002015C0, 1752, 0);
            if (sound) sound = func_0016F268(sound);
        } else {
            sound = *out;
        }
        if (!sound) return 43;
        sound->partCount = channels;
        if (!sound->name && !(mode & 0x8000000)) {
            sound->name = func_00139130(D_001B7E50->pool, 256, D_002015C0, 1763, 0);
            if (!sound->name) return 43;
        }
        if (sound->name) func_001532E8(sound->name, description->name);
        sound->rate = description->rate;
        sound->unk_54 = description->unk_124;
        sound->length = description->length;
        sound->unk_30 = sound->length;
        sound->mode = mode;
        sound->unk_2C = 0;
        sound->format = description->format;
        sound->channels = channels;
        sound->unk_3C = 0;
        sound->type = 19;
        sound->system = self;
        sound->unk_64 = self->unk_6FC;
        sound->unk_68 = 10000.0f * self->unk_6FC;
        sound->buffer = func_00138A68(self->bufferPool, 0x4000, D_002015A0, 0);
        if (!sound->buffer) return 43;
        channels = 1;
    } else {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        Description part;
        Sound *sample;
        int result;

        if (count == 1) sample = *out;
        else sample = 0;
        part = *description;
        part.channels = channels;
        if (output->createSound) {
            result = output->createSound(output ? &output->state : 0, mode, &part, &sample);
            self->soundCreated = 1;
        } else {
            result = 50;
        }
        if (result) return result;
        if (count < 2) {
            sound = sample;
            if (!sound->name && !(mode & 0x8000000)) {
                sound->name = func_00139130(D_001B7E50->pool, 256, D_002015C0, 1852, 0);
                if (!sound->name) return 43;
            }
        } else {
            sound->parts[i] = sample;
        }
        if (sample->name) func_001532E8(sample->name, description->name);
        sample->rate = description->rate;
        sample->unk_54 = description->unk_124;
        sample->mode = mode;
        sample->unk_2C = 0;
        sample->unk_30 = sample->length;
        sample->format = description->format;
        sample->channels = channels;
        sample->unk_3C = 0;
        sample->type = 19;
        sample->system = self;
        sample->unk_64 = self->unk_6FC;
        sample->unk_68 = 10000.0f * self->unk_6FC;
        sample->parent = sound;
    }
    rangeStart = description->rangeStart;
    rangeEnd = description->rangeEnd;
    if (!rangeEnd) rangeEnd = sound->length - 1;
    sound->methods[43].call((char *)sound + sound->methods[43].delta, rangeStart, 2, rangeEnd, 2);
    *out = sound;
    return 0;
}
