struct Object_54 {
    float field_0;
    unsigned char reserved_4[0x30];
    int field_34;
};

struct Moby {
    unsigned char reserved_0[0x54];
    struct Object_54 *field_54;
    unsigned char reserved_58[0x18];
    float field_70;
    unsigned char reserved_74[0x2];
    signed char field_76;
};

int Lvl04PistonSpawner_Init__FP4Moby(struct Moby *object)
{
    float value_1;
    struct Object_54 *object_1;

    object_1 = object->field_54;
    object_1->field_34 = 0;
    value_1 = object_1->field_0 * 30.0f;
    object_1->field_0 = value_1;
    object->field_70 = value_1;
    object->field_76 = 0;
    return 1;
}
