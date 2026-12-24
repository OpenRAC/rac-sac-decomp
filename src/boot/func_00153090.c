/* func_00153090 -- 28 bytes.
 *
 * A function of the boot executable at 0x00153090; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the member at 0xF0 of the object. Returns 37 without a destination,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0xF0];
    int field_F0;
} Object;

int func_00153090(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_F0;
    return 0;
}
