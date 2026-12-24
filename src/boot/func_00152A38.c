/* func_00152A38 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152A38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the member at 0x88 of the object. Returns 37 without a destination,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x88];
    int field_88;
} Object;

int func_00152A38(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_88;
    return 0;
}
