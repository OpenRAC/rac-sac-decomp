/* func_0014A5E8 -- 1024 bytes.
 *
 * A function of the boot executable at 0x0014A5E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up the object for a system. It clears the state with func_0014B5D8,
 * fills the settings of its four slots with the byte 0xCC, numbers them
 * and applies the default settings with func_0014A9E8. Unless the first
 * slot already has its table of voices, it allocates one entry for each
 * voice of the system and copies the default voice settings into each; it
 * returns 43 when the allocation fails. The offset of that first slot is
 * computed from its number 0, as in the retail code. The six level values
 * and field_228 become 0, and the object inside the system itself is
 * marked with 1. Returns 0.
 */

typedef struct {
    int index;              /* 0x00 */
    int field_04;
    float field_08;
    float field_0C;
    int field_10;
    int field_14;
    int field_18;
    float field_1C;
    float field_20;
    float field_24;
    int field_28;
    float field_2C;
    float field_30[3];
    int field_3C;
    float field_40;
    float field_44[3];
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    int field_78;
} Settings;                 /* 0x7C */

typedef struct {
    int field_00[17];
    unsigned int flags;     /* 0x44 */
    int field_48;
} VoiceSettings;            /* 0x4C */

typedef struct {
    VoiceSettings settings; /* 0x00 */
    int field_4C;
    float field_50;
} Voice;                    /* 0x54 */

typedef struct {
    int field_00;
    Voice *voices;          /* 0x04 */
    Settings settings;      /* 0x08 */
} Slot;                     /* 0x84 */

typedef struct System System;

typedef struct {
    char pad_000[0x10];
    Slot slots[4];          /* 0x010 */
    System *system;         /* 0x220 */
    int field_224;
    float field_228;
    int field_22C;
    int field_230;
    int field_234;
    int field_238;
    float field_23C;
    float field_240;
    float field_244;
    float field_248;
    float field_24C;
    float field_250;
} Object;

struct System {
    char pad_000[0x154];
    int voiceCount;         /* 0x154 */
    char pad_158[0x930];
    Object object;          /* 0xA88 */
};

typedef struct {
    int field_00;
    void *pool;             /* 0x04 */
} Global;

extern Global *D_001B7E50;
extern const Settings D_00200F88;
extern const VoiceSettings D_00201008;
extern const char D_00201058[];

extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern void *func_001848AC(void *memory, int value, unsigned int size);
extern int func_0014A9E8(Object *self, const Settings *settings);
extern int func_0014B5D8(Object *self, int flag);

int func_0014A5E8(Object *self, System *system, int argument_2, int argument_3)
{
    Settings settings = D_00200F88;
    int i;

    func_0014B5D8(self, 0);
    self->system = system;
    self->field_238 = argument_3;
    for (i = 0; i < 4; i++) {
        func_001848AC(&self->slots[i].settings, 0xCC, sizeof(Settings));
        self->slots[i].settings.index = i;
        func_0014A9E8(self, &settings);
    }
    i = 0;
    if (!self->slots[i].voices) {
        VoiceSettings voice = D_00201008;
        int j;

        voice.flags |= 0x10;
        self->slots[i].voices = func_00139130(D_001B7E50->pool,
            self->system->voiceCount * sizeof(Voice), D_00201058, 138, 0);
        if (!self->slots[i].voices) return 43;
        for (j = 0; j < self->system->voiceCount; j++) {
            self->slots[i].voices[j].settings = voice;
            self->slots[i].voices[j].field_4C = 0;
            self->slots[i].voices[j].field_50 = 0.0f;
        }
    }
    self->field_23C = self->field_240 = self->field_244 = 0.0f;
    self->field_250 = self->field_24C = self->field_248 = 0.0f;
    self->field_228 = 0.0f;
    self->field_230 = argument_2;
    if (self == &system->object) self->field_22C = 1;
    return 0;
}
