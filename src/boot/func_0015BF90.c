/* func_0015BF90 -- 88 bytes.
 *
 * A function of the boot executable at 0x0015BF90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the state of the output object and the result pointer to the
 * function at offset 0x78 of the output object, after setting the second
 * word of the state to 0. Returns the result of that call, 0 if there is no
 * such function, 78 without an output object and 37 without a place for the
 * result.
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
    char pad_24[0x54];
    int (*callback)(State *state, int *result);
} Output;

typedef struct System {
    char pad_000[0x4F0];
    Output *output;
} System;

int func_0015BF90(System *self, int *result)
{
    if (!result) return 37;
    if (!self->output) return 78;
    if (self->output->callback) {
        self->output->state.field_04 = 0;
        return self->output->callback(self->output ? &self->output->state : 0, result);
    }
    return 0;
}
