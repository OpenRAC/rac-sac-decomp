struct Moby {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x2A];
    float field_70;
};

void NefariousBomb_Charging__FP4Moby(struct Moby *object)
{
    if (object->field_70 > 15.0f) {
        object->field_70 = 0.0f;
        object->field_45 = 3;
    }
    object->field_70 = (float) (object->field_70 + 1.0f);
}
