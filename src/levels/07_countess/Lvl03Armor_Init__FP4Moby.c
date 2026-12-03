struct Moby {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x1E];
    int field_64;
};

int Lvl03Armor_Init__FP4Moby(struct Moby *object)
{
    object->field_45 = 1;
    object->field_64 = (int) (object->field_64 | 0x10);
    return 1;
}
