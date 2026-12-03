struct Object_54 {
    unsigned char reserved_0[0x28];
    float field_28;
    unsigned char reserved_2c[0x4];
    unsigned char field_30;
};

struct Moby {
    unsigned char reserved_0[0x54];
    struct Object_54 *field_54;
    unsigned char reserved_58[0x18];
    float field_70;
    unsigned char reserved_74[0x2];
    unsigned char field_76;
};

int Lvl04SimpleGondolaCtrl_Init__FP4Moby(struct Moby *object)
{
    struct Object_54 *object_1;

    object_1 = object->field_54;
    object_1->field_28 = (float) (object_1->field_28 * 30.0f);
    object->field_76 = (unsigned char) object_1->field_30;
    object->field_70 = (float) object_1->field_28;
    return 1;
}
