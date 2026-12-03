struct ApeAnimChannelFloat {
    unsigned char reserved_0[0xC];
    signed char field_c;
    unsigned char reserved_d[0x23];
    float field_30;
};

void WeightedAverageFinalize__19ApeAnimChannelFloatPff(struct ApeAnimChannelFloat *object, float *argument_2, float argument_3)
{
    if (argument_3 != 0.0f) {
        object->field_30 = (float) (*argument_2 / argument_3);
    }
    object->field_c = 1;
}
