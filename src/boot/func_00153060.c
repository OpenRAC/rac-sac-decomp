/* func_00153060 -- 28 bytes.
 *
 * A function of the boot executable at 0x00153060; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the member at 0xEC of the object. Returns 37 without a destination,
 * otherwise 0.
 */

typedef struct Object {
    char pad_00[0xEC];
    int field_EC;
} Object;

int func_00153060(Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_EC;
    return 0;
}
