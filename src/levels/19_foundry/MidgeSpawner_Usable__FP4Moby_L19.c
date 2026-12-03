struct Moby {
    unsigned char reserved_0[0x70];
    float field_70;
};

int MidgeSpawner_Usable__FP4Moby(struct Moby *object)
{
    int value_1;

    value_1 = 1;
    if (!(fabsf(object->field_70) <= 0.00001f)) {
        value_1 = 0;
    }
    return value_1;
}
