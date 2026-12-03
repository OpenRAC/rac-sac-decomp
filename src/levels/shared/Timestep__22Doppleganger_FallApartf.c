struct Object_4_10_58 {
    unsigned char reserved_0[0x54];
    int field_54;
};

struct Object_4_10 {
    unsigned char reserved_0[0x58];
    struct Object_4_10_58 *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Doppleganger_FallApart {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x8];
    float field_10;
};

void Timestep__22Doppleganger_FallApartf(struct Doppleganger_FallApart *object, float argument_2)
{
    if (object->field_4->field_10->field_58->field_54 == 0) {
        object->field_10 = (float) (object->field_10 + argument_2);
    }
}
