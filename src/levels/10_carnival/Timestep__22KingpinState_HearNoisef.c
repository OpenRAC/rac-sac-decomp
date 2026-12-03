struct Object_4_10_58 {
    unsigned char reserved_0[0x7C];
    float field_7c;
};

struct Object_4_10 {
    unsigned char reserved_0[0x58];
    struct Object_4_10_58 *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct KingpinState_HearNoise {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Timestep__22KingpinState_HearNoisef(struct KingpinState_HearNoise *object, float argument_2)
{
    float value_1;
    struct Object_4_10_58 *object_1;

    object_1 = object->field_4->field_10->field_58;
    value_1 = object_1->field_7c - argument_2;
    object_1->field_7c = value_1;
    if (value_1 < 0.0f) {
        object_1->field_7c = 0.0f;
    }
}
