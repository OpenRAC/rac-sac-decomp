/* func_0013E8E8 -- 880 bytes.
 *
 * A function of the boot executable at 0x0013E8E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a channel the default values of its first voice: volume, frequency, pan,
 * priority and, when there is one, a mask of output positions. They come from
 * the sound of the voice, or else from its other data. A sound can also have a
 * range for volume, frequency and pan, by which the value is varied at random.
 * Returns 36 without a voice and 33 when the voice has neither source. The game
 * reduces the random number modulo 32768 although it is always below that.
 */

typedef struct Sound {
    char pad_00[0x40];
    int count;            /* 0x40 */
    float volume;         /* 0x44 */
    float frequency;      /* 0x48 */
    float pan;            /* 0x4C */
    int priority;         /* 0x50 */
    int mask;             /* 0x54 */
    float frequencyRange; /* 0x58 */
    float volumeRange;    /* 0x5C */
    float panRange;       /* 0x60 */
} Sound;

typedef struct SoundData {
    char pad_00[0xE8];
    float volume;         /* 0xE8 */
    float frequency;      /* 0xEC */
    float pan;            /* 0xF0 */
    int priority;         /* 0xF4 */
} SoundData;

typedef struct Real {
    char pad_00[0x14];
    Sound *sound;           /* 0x14 */
    SoundData *data;        /* 0x18 */
} Real;

typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];      /* 0x34 */
    char pad_74[0xC];
    int priority;         /* 0x80 */
    char pad_84[0x104];
    float unk_188;
    float unk_18C;
    float unk_190;
    float unk_194;
    float unk_198;
    float unk_19C;
} Channel;

typedef struct GlobalState {
    char pad_00[0x50];
    int seed;             /* 0x50 */
} GlobalState;

extern GlobalState *D_001B7E50;

extern int func_00140FC0(Channel *channel, float volume, int unk);
extern int func_001411D8(Channel *channel, float pan, int unk);
extern int func_001414B0(Channel *channel, float a, float b, float c, float d,
                         float e, float f, float g, float h, int unk);
extern int func_00144028(Channel *channel, float frequency);
extern void *func_001848AC(void *dest, int value, unsigned int size);

static __inline__ int Random(void)
{
    D_001B7E50->seed = D_001B7E50->seed * 214013LL + 2531011;
    return (D_001B7E50->seed >> 16) & 0x7FFF;
}

int func_0013E8E8(Channel *self)
{
    float volume, frequency, pan;
    float volumeRange, frequencyRange, panRange;
    float newVolume, newFrequency, newPan;
    int priority, mask, count;

    if (!self->reals[0]) return 36;
    if (self->reals[0]->sound) {
        Sound *sound = self->reals[0]->sound;
        priority = sound->priority;
        frequency = sound->frequency;
        volume = sound->volume;
        pan = sound->pan;
        frequencyRange = sound->frequencyRange;
        volumeRange = sound->volumeRange;
        panRange = sound->panRange;
        count = sound->count;
        mask = sound->mask;
    } else if (!self->reals[0]->data) {
        return 33;
    } else {
        SoundData *data = self->reals[0]->data;
        priority = data->priority;
        frequency = data->frequency;
        volume = data->volume;
        pan = data->pan;
        frequencyRange = 0.0f;
        volumeRange = 0.0f;
        panRange = 0.0f;
        count = 0;
        mask = 0;
    }
    self->priority = priority;
    self->unk_188 = 0.0f;
    self->unk_190 = 0.0f;
    self->unk_198 = 0.0f;
    self->unk_18C = 0.0f;
    self->unk_194 = 0.0f;
    self->unk_19C = 0.0f;
    newFrequency = frequency;
    newVolume = volume;
    newPan = pan;
    if (frequencyRange > 0.0f) {
        newFrequency += frequencyRange * ((float)(Random() % 32768) / 16384.0f - 1.0f);
    }
    if (volumeRange > 0.0f) {
        newVolume += volumeRange * ((float)(Random() % 32768) / 16384.0f - 1.0f);
    }
    if (panRange > 0.0f) {
        newPan += panRange * ((float)(Random() % 32768) / 8192.0f - 2.0f);
    }
    func_00144028(self, newFrequency);
    func_00140FC0(self, newVolume, 0);
    if (mask & 0xFFFFF) {
        float levels[16];
        int bit = 1;
        int i, n = 0;
        func_001848AC(levels, 0, sizeof(levels));
        for (i = 0; i < count; i++) {
            if (mask & bit) levels[n++] = 1.0f;
            bit <<= 1;
        }
        func_001414B0(self, levels[0], levels[1], levels[2], levels[3],
                      levels[4], levels[5], levels[6], levels[7], 1);
    } else {
        func_001411D8(self, newPan, 1);
    }
    return 0;
}
