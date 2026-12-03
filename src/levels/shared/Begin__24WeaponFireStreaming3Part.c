extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(void *, unsigned int, unsigned int, unsigned int, float, float);

struct Object_4_10 {
    unsigned char reserved_0[0x268];
    int field_268;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    signed char *field_c;
    struct Object_4_10 *field_10;
};

struct Object_C {
    unsigned int field_0;
    unsigned int field_4;
    unsigned int field_8;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x4];
    struct Object_C *field_c;
};

void Begin__24WeaponFireStreaming3Part(struct Object *object)
{
    struct Object_4_10 *object_2;
    struct Object_C *object_1;

    object_1 = object->field_c;
    object_2 = object->field_4->field_10;
    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(object_2, object_1->field_4, object_1->field_8, object_1->field_0, 0.0f, 0.1f);
    object_2->field_268 = (int) (object_2->field_268 | 1);
    *object->field_4->field_c = 0;
}
