/* func_0014E2F8 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014E2F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the value at offset 0x10 into *value. Returns 37 without a place for
 * the result, otherwise 0.
 */

struct Object {
    unsigned char reserved_0[0x10];
    int field_10;
};

int func_0014E2F8(struct Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_10;
    return 0;
}
