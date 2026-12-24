/* func_00158218 -- 620 bytes.
 *
 * A function of the boot executable at 0x00158218; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the index against the count the output reports, then collects seven
 * values through the output's callbacks that are set. Three of them are kept
 * in the output, the other four go to the caller's pointers that are not null.
 * Returns 0 or an error code.
 * The output is tested for null before each callback although it was used
 * before, as the original instructions show.
 * The word at 0x10 is also tested again after the count was read.
 */

typedef struct OutputState {
    int field_00;
} OutputState;

typedef struct Output {
    char pad_00[0x1C];
    OutputState state;      /* 0x1C */
    int field_20;           /* 0x20 */
    char pad_24[0x08];
    int field_2C;           /* 0x2C */
    char pad_30[0x14];
    int field_44;           /* 0x44 */
    int field_48;           /* 0x48 */
    int field_4C;           /* 0x4C */
    char pad_50[0x10];
    int (*callback_60)(OutputState *state, int *count);  /* 0x60 */
    char pad_64[0x04];
    int (*callback_68)(OutputState *state, int index, int *value0);  /* 0x68 */
    char pad_6C[0x40];
    int (*callback_AC)(OutputState *state, int index, int *value0, int *value1, int *value2, int *value3);  /* 0xAC */
    int (*callback_B0)(OutputState *state, int index, int *value0, int *value1, int *value2, int *value3,
                       int *value4, int *value5, int *value6);  /* 0xB0 */
} Output;

typedef struct System {
    char pad_000[0x10];
    int field_10;           /* 0x010 */
    char pad_014[0x4DC];
    Output *output;         /* 0x4F0 */
    int outputId;           /* 0x4F4 */
} System;

extern int func_00157E68(System *self, int id);
extern int func_0014A4E0(int *flag);

static __inline__ int GetCount(System *self, int *count)
{
    int flag;
    int result;

    if (self->field_10 == 0) {
        result = func_00157E68(self, self->outputId);
        if (result != 0) {
            *count = 0;
            return result;
        }
    }
    flag = 0;
    result = func_0014A4E0(&flag);
    if (result != 0) {
        return result;
    }
    if (flag != 0) {
        self->output->field_2C = 0;
    }
    if (self->output->callback_60 != 0) {
        self->output->field_20 = 0;
        return self->output->callback_60(self->output ? &self->output->state : 0, count);
    }
    *count = 0;
    return 0;
}

int func_00158218(System *self, int index, int *out0, int *out1, int *out2, int *out3)
{
    int count;
    int result;
    int value0;
    int value1;
    int value2;
    int value3;
    int value4;
    int value5;
    int value6;

    if (self->field_10 != 0) {
        return 32;
    }
    result = GetCount(self, &count);
    if (result != 0) {
        return result;
    }
    if (index < 0 || index >= count) {
        return 37;
    }
    if (self->field_10 == 0) {
        result = func_00157E68(self, self->outputId);
        if (result != 0) {
            return result;
        }
    }
    value0 = 0;
    value1 = 0;
    value2 = 0;
    value3 = 2;
    value4 = 0;
    value5 = 0;
    value6 = 0;
    if (self->output->callback_B0 != 0) {
        self->output->field_20 = 0;
        result = self->output->callback_B0(self->output ? &self->output->state : 0, index, &value0, &value1,
                                           &value2, &value3, &value4, &value5, &value6);
        if (result != 0) {
            return result;
        }
    }
    if (self->output->callback_AC != 0) {
        self->output->field_20 = 0;
        result = self->output->callback_AC(self->output ? &self->output->state : 0, index, &value0, &value1,
                                         &value2, &value3);
        if (result != 0) {
            return result;
        }
    } else if (self->output->callback_68 != 0) {
        self->output->field_20 = 0;
        result = self->output->callback_68(self->output ? &self->output->state : 0, index, &value0);
        if (result != 0) {
            return result;
        }
    }
    self->output->field_44 = value4;
    self->output->field_48 = value5;
    self->output->field_4C = value6;
    if (out0 != 0) {
        *out0 = value0;
    }
    if (out1 != 0) {
        *out1 = value1;
    }
    if (out2 != 0) {
        *out2 = value2;
    }
    if (out3 != 0) {
        *out3 = value3;
    }
    return 0;
}
