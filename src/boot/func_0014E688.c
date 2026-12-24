/* func_0014E688 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014E688; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the value at offset 0x14 into *value. Returns 37 without a place for
 * the result, otherwise 0.
 */

struct Object {
    unsigned char reserved_0[0x14];
    int field_14;
};

int func_0014E688(struct Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_14;
    return 0;
}
