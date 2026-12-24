/* func_0015B7A8 -- 260 bytes.
 *
 * A function of the boot executable at 0x0015B7A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Selects the driver of a system by number, -1 for the first one. The number
 * is checked against the count of drivers, which is asked from the output as
 * func_0015B6F0 does. Returns 0, 37 for a number out of range, 50 once the
 * system is initialised, or the error of the count.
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
    char pad_4F8[0x14];
    int driver;
} System;

extern int func_0014A4E0(int *flags);
extern int func_00157E68(System *self, int outputType);

static __inline__ OutputState *GetState(Output *output)
{
    return output ? &output->state : 0;
}

static __inline__ int GetDriverCount(System *self, int *count)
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

int func_0015B7A8(System *self, int driver)
{
    int count = 0;
    int result;

    result = GetDriverCount(self, &count);
    if (result) return result;
    if (driver < -1 || driver >= count) return 37;
    if (driver == -1) driver = 0;
    if (self->initialised) return 50;
    self->driver = driver;
    return 0;
}
