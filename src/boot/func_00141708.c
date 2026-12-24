/* func_00141708 -- 712 bytes.
 *
 * A function of the boot executable at 0x00141708; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the levels of one output speaker of a channel for each of its inputs,
 * each limited to 0 to 1, in the level table of the channel, which is taken
 * from the pool of the system on first use, and selects the level table mode
 * (2). Which speakers exist depends on the speaker mode of the system; in mode
 * 3 the speakers 4 and 5 take the places 2 and 3. With a request to apply them
 * at once, and unless the first voice has mode bit 0x10, the voices get the
 * levels. Returns 37 without levels or for a speaker out of range, 76 for
 * too many inputs, 38 for a speaker the mode does not have, 43 without memory,
 * otherwise the first error of a voice or 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int speaker, float *levels, int count);
} Method;
typedef struct Real {
    char pad_00[0x1C];
    int mode;
    char pad_20[0x2C];
    Method *methods;
} Real;
typedef struct BufferPool {
    int unk_00;
    void *buffers;
    void *system;
} BufferPool;
typedef struct System {
    char pad_000[0x504];
    int inputCount;     /* 0x504 */
    int outputCount;    /* 0x508 */
    char pad_50C[0x460];
    BufferPool pool;    /* 0x96C */
    char pad_978[0xC];
    int speakerMode;    /* 0x984 */
} System;
typedef struct Channel {
    char pad_000[0x2C];
    System *system;     /* 0x02C */
    int realCount;
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
    int mode;           /* 0x07C */
    char pad_080[0xB8];
    float *levels;      /* 0x138 */
} Channel;

extern void *func_001848AC(void *dest, int value, unsigned int size);
extern int func_0015D2D8(BufferPool *pool, float **data);

int func_00141708(Channel *self, int speaker, float *levels, int count, int update)
{
    float applied[16];
    int i;
    int result = 0;

    if (!levels) return 37;
    if (count > self->system->inputCount) return 76;
    if (self->system->speakerMode == 7) {
        if (speaker < 0 || speaker >= 6) return 37;
    } else {
        if (speaker < 0 || speaker >= self->system->outputCount) return 37;
    }
    switch (self->system->speakerMode) {
    case 1:
        if (speaker != 0) return 38;
        break;
    case 2:
        if (speaker != 0 && speaker != 1) return 38;
        break;
    case 3:
        if (speaker != 0 && speaker != 1 && speaker != 4 && speaker != 5) return 38;
        if (speaker == 4) speaker = 2;
        if (speaker == 5) speaker = 3;
        break;
    case 4:
        if (speaker != 0 && speaker != 1 && speaker != 4 && speaker != 5 && speaker != 2) return 38;
        break;
    case 5:
    case 7:
        if (speaker != 0 && speaker != 1 && speaker != 4 && speaker != 5 && speaker != 2 && speaker != 3) return 38;
        break;
    case 6:
        if (speaker >= 8) return 38;
        break;
    }
    func_001848AC(applied, 0, sizeof(applied));
    if (!self->levels) {
        func_0015D2D8(&self->system->pool, &self->levels);
        if (!self->levels) return 43;
    }
    for (i = 0; i < count; i++) {
        float level = levels[i];
        if (level < 0.0f) level = 0.0f;
        if (level > 1.0f) level = 1.0f;
        self->levels[speaker * self->system->inputCount + i] = level;
        applied[i] = level;
    }
    self->mode = 2;
    if (self->reals[0]->mode & 0x10) return 0;
    if (update) {
        for (i = 0; i < self->realCount; i++) {
            Real *real = self->reals[i];
            int error = real->methods[20].call((char *)real + real->methods[20].delta, speaker, applied, count);
            if (!result) result = error;
        }
    }
    return result;
}
