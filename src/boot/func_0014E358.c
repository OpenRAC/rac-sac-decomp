/* func_0014E358 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014E358; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the value at offset 0x2C into *value. Returns 37 without a place for
 * the result, otherwise 0.
 */

struct Object {
    unsigned char reserved_0[0x2C];
    int field_2C;
};

int func_0014E358(struct Object *self, int *value)
{
    if (!value) return 37;
    *value = self->field_2C;
    return 0;
}
