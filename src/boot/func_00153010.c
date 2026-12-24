/* func_00153010 -- 60 bytes.
 *
 * A function of the boot executable at 0x00153010; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the function at 0xA8 of the voice with the state of the voice and
 * returns its result, or 25 when there is no voice or no such function.
 * Further arguments are only passed on: their number and types are not known,
 * three integers are an assumption.
 */

typedef struct Voice {
    char pad_00[0x1C];
    int field_1C;
    char pad_20[0xA8 - 0x20];
    int (*field_A8)(void *state, int a, int b, int c);
} Voice;

typedef struct Object {
    char pad_00[0x3C];
    Voice *voice;   /* 0x3C */
} Object;

int func_00153010(Object *self, int a, int b, int c)
{
    if (self->voice && self->voice->field_A8) {
        return self->voice->field_A8(&self->voice->field_1C, a, b, c);
    }
    return 25;
}
