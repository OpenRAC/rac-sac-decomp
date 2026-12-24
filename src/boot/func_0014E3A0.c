/* func_0014E3A0 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014E3A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the value at offset 0x34 into *value. Returns 37 without a place for
 * the result, otherwise 0.
 */

struct Object {
    unsigned char reserved_0[0x34];
    float field_34;
};

int func_0014E3A0(struct Object *self, float *value)
{
    if (!value) return 37;
    *value = self->field_34;
    return 0;
}
