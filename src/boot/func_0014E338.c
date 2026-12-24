/* func_0014E338 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014E338; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the value at offset 0x28 into *value. Returns 37 without a place for
 * the result, otherwise 0.
 */

struct Object {
    unsigned char reserved_0[0x28];
    int field_28;
};

int func_0014E338(struct Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_28;
    return 0;
}
