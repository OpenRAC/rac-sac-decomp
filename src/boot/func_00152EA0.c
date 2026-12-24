/* func_00152EA0 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152EA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the member at 0x18 of the object. Returns 37 without a destination,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x18];
    int field_18;
} Object;

int func_00152EA0(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_18;
    return 0;
}
