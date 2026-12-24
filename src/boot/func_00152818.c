/* func_00152818 -- 136 bytes.
 *
 * A function of the boot executable at 0x00152818; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Limits two values to the range 0 to 360 and a third one to the range 0 to
 * 1, stores them in the object and returns 0.
 */

typedef struct Object {
    char pad_00[0x6C];
    float field_6C;
    float field_70;
    float field_74;
} Object;

int func_00152818(Object *self, float a, float b, float c)
{
    if (a < 0.0f) a = 0.0f;
    if (b < 0.0f) b = 0.0f;
    if (a > 360.0f) a = 360.0f;
    if (b > 360.0f) b = 360.0f;
    if (c < 0.0f) c = 0.0f;
    if (c > 1.0f) c = 1.0f;
    self->field_6C = a;
    self->field_70 = b;
    self->field_74 = c;
    return 0;
}
