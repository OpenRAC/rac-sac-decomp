/* func_0015C0D8 -- 104 bytes.
 *
 * A function of the boot executable at 0x0015C0D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the state of the output object and the three result pointers to the
 * function at offset 0xC8 of the output object, after setting the second
 * word of the state to 0. Without an output object or such a function the
 * three results that are not null become 0. Returns 0.
 * The output pointer is tested for null again when the address of the state
 * is formed.
 */

typedef struct State {
    int unk_00;
    int field_04;
} State;

typedef struct Output {
    char pad_00[0x1C];
    State state;
    char pad_24[0xA4];
    int (*callback)(State *state, int *first, int *second, int *third);
} Output;

typedef struct System {
    char pad_000[0x4F0];
    Output *output;
} System;

int func_0015C0D8(System *self, int *first, int *second, int *third)
{
    if (self->output && self->output->callback) {
        self->output->state.field_04 = 0;
        self->output->callback(self->output ? &self->output->state : 0, first, second, third);
    } else {
        if (first) *first = 0;
        if (second) *second = 0;
        if (third) *third = 0;
    }
    return 0;
}
