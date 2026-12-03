struct Object_54 {
    unsigned char reserved_0[0x60];
    signed char field_60;
};

struct Moby {
    unsigned char reserved_0[0x54];
    struct Object_54 *field_54;
    unsigned char reserved_58[0xC];
    int field_64;
};

void Doppleganger_TurnOffImmunity__FP4Moby(struct Moby *object)
{
    object->field_64 = (int) (object->field_64 & ~0x400);
    object->field_54->field_60 = 0;
}
