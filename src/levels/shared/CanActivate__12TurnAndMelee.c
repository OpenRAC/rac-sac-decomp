extern void * ENEMYTARGET_GetTargetPos__FUi(unsigned int);

struct Object_4_10 {
    unsigned char reserved_0[0x30];
    float field_30;
    unsigned char reserved_34[0x4];
    float field_38;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Object_C {
    unsigned char reserved_0[0x38];
    float field_38;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x4];
    struct Object_C *field_c;
    unsigned int *field_10;
};

int CanActivate__12TurnAndMelee(struct Object *object)
{
    struct Object_4_10 *object_1;
    float *value_2;
    float value_3;
    float value_4;

    object_1 = object->field_4->field_10;

    value_2 = (float *)ENEMYTARGET_GetTargetPos__FUi(*object->field_10);
    value_4 = *value_2 - object_1->field_30;
    value_3 = value_2[2] - object_1->field_38;
    return value_4 * value_4 + value_3 * value_3 <= object->field_c->field_38;
}
