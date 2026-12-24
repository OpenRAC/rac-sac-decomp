/* func_0014A9E8 -- 1572 bytes.
 *
 * A function of the boot executable at 0x0014A9E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores new settings in the slot that they name, most values limited to
 * its range; returns 70 when the slot number is not 0 to 3. The old settings
 * are copied to a local first, and that copy is not used afterwards. When
 * the object is the one inside its system and the current output has a
 * routine for it, the result of that routine, called with the stored
 * settings, is returned, otherwise 0. The output is tested for null only
 * after its routine has been read, as in the retail code.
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
    int field_00;
    void *voices;           /* 0x04 */
    Settings settings;      /* 0x08 */
} Slot;                     /* 0x84 */

typedef struct Output Output;

typedef struct {
    int field_00;
} OutputState;

struct Output {
    char pad_00[0x1C];
    OutputState state;      /* 0x1C */
    char pad_20[0xD0];
    int (*setSettings)(OutputState *state, Settings *settings); /* 0xF0 */
};

typedef struct System System;

typedef struct {
    char pad_000[0x10];
    Slot slots[4];          /* 0x010 */
    System *system;         /* 0x220 */
} Object;

struct System {
    char pad_000[0x4F0];
    Output *output;         /* 0x4F0 */
    char pad_4F4[0x594];
    Object object;          /* 0xA88 */
};

#define CLAMP(value, low, high) \
    ((value) < (low) ? (low) : (value) > (high) ? (high) : (value))

int func_0014A9E8(Object *self, const Settings *settings)
{
    Settings *target;
    Settings old;
    int index = settings->index;

    if (index < 0 || index >= 4) return 70;
    target = &self->slots[index].settings;
    old = *target;
    target->index = CLAMP(settings->index, 0, 3);
    target->field_04 = CLAMP(settings->field_04, -1, 25);
    target->field_08 = CLAMP(settings->field_08, 1.0f, 100.0f);
    target->field_0C = CLAMP(settings->field_0C, 0.0f, 1.0f);
    target->field_10 = CLAMP(settings->field_10, -10000, 0);
    target->field_14 = CLAMP(settings->field_14, -10000, 0);
    target->field_18 = CLAMP(settings->field_18, -10000, 0);
    target->field_1C = CLAMP(settings->field_1C, 0.1f, 20.0f);
    target->field_20 = CLAMP(settings->field_20, 0.1f, 2.0f);
    target->field_24 = CLAMP(settings->field_24, 0.1f, 2.0f);
    target->field_28 = CLAMP(settings->field_28, -10000, 1000);
    target->field_2C = CLAMP(settings->field_2C, 0.0f, 0.3f);
    target->field_30[0] = settings->field_30[0];
    target->field_30[1] = settings->field_30[1];
    target->field_30[2] = settings->field_30[2];
    target->field_3C = CLAMP(settings->field_3C, -10000, 2000);
    target->field_40 = CLAMP(settings->field_40, 0.0f, 0.1f);
    target->field_44[0] = settings->field_44[0];
    target->field_44[1] = settings->field_44[1];
    target->field_44[2] = settings->field_44[2];
    target->field_50 = CLAMP(settings->field_50, 0.075f, 0.25f);
    target->field_54 = CLAMP(settings->field_54, 0.0f, 1.0f);
    target->field_58 = CLAMP(settings->field_58, 0.04f, 4.0f);
    target->field_5C = CLAMP(settings->field_5C, 0.0f, 1.0f);
    target->field_60 = CLAMP(settings->field_60, -100.0f, 0.0f);
    target->field_64 = CLAMP(settings->field_64, 1000.0f, 20000.0f);
    target->field_68 = CLAMP(settings->field_68, 20.0f, 1000.0f);
    target->field_6C = CLAMP(settings->field_6C, 0.0f, 10.0f);
    target->field_70 = CLAMP(settings->field_70, 0.0f, 100.0f);
    target->field_74 = CLAMP(settings->field_74, 0.0f, 100.0f);
    target->field_78 = settings->field_78;
    if (self == &self->system->object) {
        Output *output = self->system->output;

        if (output->setSettings) {
            return output->setSettings(output ? &output->state : 0,
                                       &self->slots[index].settings);
        }
    }
    return 0;
}
