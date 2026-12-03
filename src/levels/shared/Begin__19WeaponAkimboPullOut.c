extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(void *, unsigned int, unsigned int, unsigned int, float, float);

struct Object_4 {
    unsigned char reserved_0[0x10];
    void *field_10;
};

struct Object_C {
    unsigned int field_0;
    unsigned int field_4;
    unsigned char reserved_8[0x4];
    unsigned int field_c;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x4];
    struct Object_C *field_c;
};

void Begin__19WeaponAkimboPullOut(struct Object *object)
{
    struct Object_C *object_1;

    object_1 = object->field_c;
    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(object->field_4->field_10, object_1->field_4, object_1->field_c, object_1->field_0, 0.0f, 0.1f);
}
