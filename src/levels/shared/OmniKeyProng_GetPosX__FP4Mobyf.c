struct MobyData {
    int field_0;
    unsigned char reserved_4[0xAD4];
    int field_ad8;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

float OmniKeyProng_GetPosX__FP4Mobyf(struct Moby *object, float argument_2)
{
    int value_1;
    struct MobyData *object_1;

    object_1 = object->field_58;
    value_1 = object_1->field_ad8;
    return (float) ((value_1 * object_1->field_0) + 0x60) + ((float) value_1 * argument_2);
}
