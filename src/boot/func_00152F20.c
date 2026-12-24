/* func_00152F20 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152F20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the member at 0x34 of the object. Returns 37 without a destination,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x34];
    int field_34;
} Object;

int func_00152F20(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_34;
    return 0;
}
