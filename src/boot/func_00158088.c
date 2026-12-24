/* func_00158088 -- 396 bytes.
 *
 * A function of the boot executable at 0x00158088; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the index against the count the output reports, then calls the
 * output's callback at 0xA8 if it is set, or else the one at 0x64, and
 * returns its result. Returns an error code if a step fails.
 * The output is tested for null before each callback although it was used
 * before, as the original instructions show.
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
    int (*callback_64)(OutputState *state, int index, char *buffer, int size);  /* 0x64 */
    char pad_68[0x40];
    int (*callback_A8)(OutputState *state, int index, char *buffer, int size, void *info);  /* 0xA8 */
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

int func_00158088(System *self, int index, char *buffer, int size, void *info)
{
    int count;
    int result;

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
    if (self->output->callback_A8 != 0) {
        self->output->field_20 = 0;
        return self->output->callback_A8(self->output ? &self->output->state : 0, index, buffer, size, info);
    }
    if (self->output->callback_64 != 0) {
        self->output->field_20 = 0;
        return self->output->callback_64(self->output ? &self->output->state : 0, index, buffer, size);
    }
    return 0;
}
