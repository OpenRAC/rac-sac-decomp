/* func_00149120 -- 28 bytes.
 *
 * A function of the boot executable at 0x00149120; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the word at offset 0x4C of the object to value and returns 0.
 * Returns 37 without a place for the result.
 */

typedef struct Object {
    char pad_00[0x4C];
    int field_4C;
} Object;

int func_00149120(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_4C;
    return 0;
}
