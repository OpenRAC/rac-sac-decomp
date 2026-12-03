struct Object_54 {
    unsigned char reserved_0[0x60];
    float field_60;
};

struct Moby {
    unsigned char reserved_0[0x54];
    struct Object_54 *field_54;
    float *field_58;
};

int JackOfAllTrades_IsBelowHPPcnt__FP4Mobyf(struct Moby *object, float argument_2)
{
    int value_1;

    value_1 = 1;
    if (!(*object->field_58 < (object->field_54->field_60 * argument_2))) {
        value_1 = 0;
    }
    return value_1;
}
