/* func_0015B6F0 -- 184 bytes.
 *
 * A function of the boot executable at 0x0015B6F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the number of drivers of the output of a system. Before the system
 * is initialised its output is chosen first. An output without the function
 * for it counts as having no driver. Returns 0 or an error code, 37 without
 * a place for the result.
 * The output pointer is tested for null again when the address of the state
 * is formed.
 */

typedef struct OutputState {
    int unk_00;
    int unk_04;
} OutputState;
typedef struct Output {
    char pad_00[0x1C];
    OutputState state;
    char pad_24[8];
    int unk_2C;
    char pad_30[0x30];
    int (*getDriverCount)(OutputState *state, int *count);
} Output;
typedef struct System {
    char pad_000[0x10];
    int initialised;
    char pad_014[0x4DC];
    Output *output;
    int outputType;
} System;

extern int func_0014A4E0(int *flags);
extern int func_00157E68(System *self, int outputType);

static __inline__ OutputState *GetState(Output *output)
{
    return output ? &output->state : 0;
}

int func_0015B6F0(System *self, int *count)
{
    int result;
    int flags;

    if (!count) return 37;
    if (!self->initialised) {
        result = func_00157E68(self, self->outputType);
        if (result) {
            *count = 0;
            return result;
        }
    }
    flags = 0;
    result = func_0014A4E0(&flags);
    if (result) return result;
    if (flags) self->output->unk_2C = 0;
    if (self->output->getDriverCount) {
        self->output->state.unk_04 = 0;
        return self->output->getDriverCount(GetState(self->output), count);
    }
    *count = 0;
    return 0;
}
