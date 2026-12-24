/* func_00152738 -- 60 bytes.
 *
 * A function of the boot executable at 0x00152738; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores each of three floats in the object, unless it is negative, and
 * returns 0.
 */

typedef struct Object {
    char pad_00[0x58];
    float field_58;
    float field_5C;
    float field_60;
} Object;

int func_00152738(Object *self, float a, float b, float c)
{
    if (a >= 0.0f) self->field_58 = a;
    if (b >= 0.0f) self->field_5C = b;
    if (c >= 0.0f) self->field_60 = c;
    return 0;
}
