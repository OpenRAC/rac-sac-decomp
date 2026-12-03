struct Object_4_10_58 {
    unsigned char reserved_0[0x50];
    int field_50;
};

struct Object_4_10 {
    unsigned char reserved_0[0x58];
    struct Object_4_10_58 *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct AmoeboidSmall_Suspicious {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

int CanActivate__24AmoeboidSmall_Suspicious(struct AmoeboidSmall_Suspicious *object)
{
    return (unsigned int) (object->field_4->field_10->field_58->field_50 - 1) < 2U;
}
