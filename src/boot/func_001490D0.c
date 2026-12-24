/* func_001490D0 -- 28 bytes.
 *
 * A function of the boot executable at 0x001490D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0x40 of the object. Returns 37 without a place
 * for the result, otherwise 0.
 */

typedef struct Object {
    char pad_00[0x40];
    int field_40;
} Object;

int func_001490D0(Object *self, int *out)
{
    if (!out) return 37;
    *out = self->field_40;
    return 0;
}
