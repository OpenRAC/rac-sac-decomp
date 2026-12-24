/* func_0013FED0 -- 760 bytes.
 *
 * A function of the boot executable at 0x0013FED0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares the voices of a channel for a sound. Returns 74 when unk_088 of
 * the sound is set but unk_024 or unk_098 is not. A reset clears flags of the
 * channel, puts its levels back to 1.0 and copies seven values of the sound.
 * Each voice then gets the sound, or its part of the sound when the channel
 * has several voices, and the settings of the sound, and one of its methods is
 * called. Returns 36 for a missing voice, or the error code of a
 * method that fails. The game clears the flags of the channel one by one.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;

typedef struct Sound {
    char pad_000[0x18];
    int unk_018;
    char pad_01C[0x8];
    int unk_024;
    char pad_028[0x4];
    int unk_02C;
    int unk_030;
    int unk_034;
    char pad_038[0x2C];
    float unk_064;
    float unk_068;
    float unk_06C;
    float unk_070;
    float unk_074;
    int unk_078;
    int unk_07C;
    char pad_080[0x8];
    int unk_088;
    char pad_08C[0xC];
    int unk_098;
    char pad_09C[0xC];
    struct Sound *parts[16]; /* 0x0A8 */
    char pad_0E8[0x48];
    Method *methods;        /* 0x130 */
} Sound;

typedef struct Real {
    char pad_00[0x4];
    int index;              /* 0x04 */
    char pad_08[0x4];
    struct Channel *channel; /* 0x0C */
    char pad_10[0x4];
    Sound *sound;           /* 0x14 */
    void *unk_18;
    int unk_1C;
    int flags;              /* 0x20 */
    char pad_24[0xC];
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3C;
    char pad_40[0x8];
    int unk_48;
    Method *methods;        /* 0x4C */
} Real;

typedef struct System {
    char pad_000[0x520];
    int unk_520;
    int unk_524;
    char pad_528[0x398];
    void *group;            /* 0x8C0 */
    char pad_8C4[0x1C4];
    char unk_A88[4];
} System;

typedef struct Channel {
    char pad_000[0x20];
    int unk_020;
    char pad_024[0x8];
    System *system;         /* 0x02C */
    int realCount;          /* 0x030 */
    Real *reals[16];        /* 0x034 */
    unsigned int handle;    /* 0x074 */
    int flags;              /* 0x078 */
    char pad_07C[0xC];
    void *syncNode;         /* 0x088 */
    char pad_08C[0x4];
    void *group;            /* 0x090 */
    char pad_094[0x14];
    int unk_0A8;
    char pad_0AC[0x4];
    int unk_0B0;
    int unk_0B4;
    int unk_0B8;
    int unk_0BC;
    int unk_0C0;
    int unk_0C4;
    float unk_0C8;
    char pad_0CC[0x2C];
    float levels[16];       /* 0x0F8 */
    char pad_138[0x4];
    float unk_13C;
    float unk_140;
    float unk_144;
    char pad_148[0x18];
    int unk_160;
    float unk_164;
    float unk_168;
    float unk_16C;
    float unk_170;
    float unk_174;
    float unk_178;
    int unk_17C;
    int unk_180;
    float unk_184;
    float unk_188;
    char pad_18C[0x14];
    int unk_1A0;
    int unk_1A4;
    char pad_1A8[0x4];
    float unk_1AC;
    float unk_1B0;
} Channel;

extern int func_0014BB30(void *self, int index, int channel);

int func_0013FED0(Channel *self, Sound *sound, int reset)
{
    int i;
    if (sound->unk_088 && (!sound->unk_024 || !sound->unk_098)) return 74;
    if (reset) {
        self->syncNode = 0;
        if (self->system) self->group = self->system->group;
        self->flags &= 0xFFFFFFF7;
        self->flags &= 0xFFFFFFFE;
        self->flags &= 0xFFFFFFFD;
        self->flags &= 0xFFFFFFBF;
        self->flags &= 0xFFFFFDFF;
        for (i = 0; i < 16; i++) self->levels[i] = 1.0f;
        self->unk_0C8 = 1.0f;
        self->unk_0A8 = 0;
        self->unk_0BC = 0;
        self->unk_0B8 = 0;
        self->unk_0C4 = 0;
        self->unk_0C0 = 0;
        if (self->system) {
            self->unk_0B4 = self->system->unk_524;
            self->unk_0B0 = self->system->unk_520;
        } else {
            self->unk_0B4 = 0;
            self->unk_0B0 = 0;
        }
        self->flags &= 0xFFFFFFEF;
        self->unk_140 = 1.0f;
        self->unk_16C = 1.0f;
        self->unk_144 = 1.0f;
        self->unk_188 = 0.0f;
        self->unk_13C = 1.0f;
        self->unk_164 = sound->unk_064;
        self->unk_168 = sound->unk_068;
        self->unk_160 = 0;
        self->unk_170 = sound->unk_06C;
        self->unk_174 = sound->unk_070;
        self->unk_178 = sound->unk_074;
        self->unk_17C = 0;
        self->unk_180 = 0;
        self->unk_184 = 1.0f;
        self->unk_1A0 = sound->unk_078;
        self->unk_1A4 = sound->unk_07C;
        self->unk_1AC = 1.0f;
        self->unk_1B0 = 1.0f;
        if (self->system) {
            int j;
            for (j = 0; j < 4; j++) {
                func_0014BB30(self->system->unk_A88, j, self->unk_020);
            }
        }
    }
    for (i = 0; i < self->realCount; i++) {
        int result;
        if (!self->reals[i]) return 36;
        if (sound->methods[3].call((char *)sound + sound->methods[3].delta)) {
            self->reals[i]->sound = sound;
        } else {
            self->reals[i]->sound = self->realCount > 1 ? sound->parts[i] : sound;
        }
        self->reals[i]->index = i;
        self->reals[i]->unk_18 = 0;
        self->reals[i]->unk_1C = sound->unk_018;
        self->reals[i]->unk_34 = sound->unk_02C;
        self->reals[i]->unk_38 = sound->unk_030;
        self->reals[i]->unk_30 = sound->unk_034;
        self->reals[i]->unk_3C = sound->unk_024;
        self->reals[i]->channel = self;
        self->reals[i]->unk_48 = 0;
        self->reals[i]->flags |= 0x2000;
        result = self->reals[i]->methods[7].call((char *)self->reals[i] + self->reals[i]->methods[7].delta);
        if (result) return result;
    }
    return 0;
}
