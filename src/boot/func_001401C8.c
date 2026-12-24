/* func_001401C8 -- 532 bytes.
 *
 * A function of the boot executable at 0x001401C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares the voices of a channel for the object passed as the second
 * argument. Returns 36 when the channel has no voice. Gives each voice the
 * object and fixed settings in place of those of a sound. A reset clears
 * flags of the channel, one by one, and puts its levels and other settings
 * back to fixed values. Then calls a method of each voice with the object and
 * returns the error code of the first one that fails, otherwise 0.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, void *a1);
} Method;

typedef struct Real {
    char pad_00[0x4];
    int index;              /* 0x04 */
    char pad_08[0x4];
    struct Channel *channel; /* 0x0C */
    char pad_10[0x4];
    void *sound;            /* 0x14 */
    void *unk_18;
    int unk_1C;
    int flags;              /* 0x20 */
    char pad_24[0xC];
    int unk_30;
    int unk_34;
    unsigned int unk_38;
    char pad_3C[0x10];
    Method *methods;        /* 0x4C */
} Real;

typedef struct System {
    char pad_000[0x520];
    int unk_520;
    int unk_524;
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

int func_001401C8(Channel *self, void *a1, int reset)
{
    int i;
    if (!self->reals[0]) return 36;
    for (i = 0; i < self->realCount; i++) {
        self->reals[i]->index = i;
        self->reals[i]->sound = 0;
        self->reals[i]->unk_18 = a1;
        self->reals[i]->unk_34 = 0;
        self->reals[i]->unk_38 = 0xFFFFFFFF;
        self->reals[i]->unk_30 = -1;
        self->reals[i]->unk_1C = 72;
        self->reals[i]->channel = self;
        self->reals[i]->flags |= 0x2000;
    }
    if (reset) {
        self->flags &= 0xFFFFFFF7;
        self->flags &= 0xFFFFFFFE;
        self->flags &= 0xFFFFFFFD;
        self->flags &= 0xFFFFFFBF;
        for (i = 0; i < 16; i++) self->levels[i] = 1.0f;
        self->unk_0A8 = 0;
        self->unk_0B4 = self->system->unk_524;
        self->unk_0B0 = self->system->unk_520;
        self->flags &= 0xFFFFFFEF;
        self->unk_0C8 = 1.0f;
        self->unk_140 = 1.0f;
        self->unk_16C = 1.0f;
        self->unk_144 = 1.0f;
        self->unk_188 = 0.0f;
        self->unk_13C = 1.0f;
        self->unk_164 = 1.0f;
        self->unk_168 = 10000.0f;
        self->unk_160 = 0;
        self->unk_170 = 360.0f;
        self->unk_174 = 360.0f;
        self->unk_178 = 1.0f;
        self->unk_17C = 0;
        self->unk_180 = 0;
        self->unk_184 = 1.0f;
        self->unk_1A0 = 0;
        self->unk_1A4 = 0;
        self->unk_1AC = 1.0f;
        self->unk_1B0 = 1.0f;
    }
    for (i = 0; i < self->realCount; i++) {
        Real *real = self->reals[i];
        int result = real->methods[8].call((char *)real + real->methods[8].delta, a1);
        if (result) return result;
    }
    return 0;
}
