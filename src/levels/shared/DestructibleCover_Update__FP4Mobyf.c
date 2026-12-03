struct Moby {
    unsigned char reserved_0[0x70];
    float field_70;
};

void DestructibleCover_Update__FP4Mobyf(struct Moby *object, float argument_2)
{
    float value_1;

    value_1 = object->field_70 - argument_2;
    object->field_70 = value_1;
    if (value_1 <= 0.0f) {
        object->field_70 = 0.0f;
    }
}
