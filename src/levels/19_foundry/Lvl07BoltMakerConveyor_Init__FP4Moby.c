struct Moby {
    unsigned char reserved_0[0x64];
    int field_64;
    unsigned char reserved_68[0xF];
    signed char field_77;
};

int Lvl07BoltMakerConveyor_Init__FP4Moby(struct Moby *object)
{
    object->field_77 = 0x3C;
    object->field_64 = (int) (object->field_64 | 0x80000);
    return 1;
}
