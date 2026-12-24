/* func_00152F70 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152F70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the member at 0x20 of the object. Returns 37 without a destination,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0x20];
    int field_20;
} Object;

int func_00152F70(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_20;
    return 0;
}
