/* func_0014E318 -- 28 bytes.
 *
 * A function of the boot executable at 0x0014E318; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the value at offset 0x28. Values below -1 are refused with 37.
 */

struct Object {
    unsigned char reserved_0[0x28];
    int field_28;
};

int func_0014E318(struct Object *self, int value)
{
    if (value < -1) return 37;
    self->field_28 = value;
    return 0;
}
