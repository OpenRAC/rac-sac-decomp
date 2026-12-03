extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(void *, unsigned int, unsigned int, unsigned int, float, float);

struct Object_4 {
    unsigned char reserved_0[0x10];
    unsigned char *field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x4];
    unsigned int *field_c;
};

void Begin__16WeaponAkimboIdle(struct Object *object)
{
    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff
                        (object->field_4->field_10,(object->field_c)[1], 0xffff,
                          *object->field_c, 0.0, 0.1);
    return;
}
