struct Moby {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x12];
    int *field_58;
    unsigned char reserved_5c[0x10];
    int field_6c;
};

void ButtonWallMounted_Reset__FP4Moby(struct Moby *object)
{
    *object->field_58 = 0;
    object->field_6c = 0xFF0000FF;
    object->field_45 = 0;
}
