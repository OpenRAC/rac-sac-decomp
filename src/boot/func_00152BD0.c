/* func_00152BD0 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152BD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the member at 0x110 of the object. Returns 37 without a destination,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x110];
    int field_110;
} Object;

int func_00152BD0(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_110;
    return 0;
}
