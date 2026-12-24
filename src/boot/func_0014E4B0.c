/* func_0014E4B0 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014E4B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the value at offset 0x38 into *value. Returns 37 without a place for
 * the result, otherwise 0.
 */

struct Object {
    unsigned char reserved_0[0x38];
    float field_38;
};

int func_0014E4B0(struct Object *self, float *value)
{
    if (!value) return 37;
    *value = self->field_38;
    return 0;
}
