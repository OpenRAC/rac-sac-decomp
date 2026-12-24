/* func_0014E378 -- 36 bytes.
 *
 * A function of the boot executable at 0x0014E378; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the value at offset 0x34. Negative values are refused with 37.
 */

struct Object {
    unsigned char reserved_0[0x34];
    float field_34;
};

int func_0014E378(struct Object *self, float value)
{
    if (value < 0.0f) return 37;
    self->field_34 = value;
    return 0;
}
