struct Object_4_10_58 {
    unsigned char reserved_0[0x30];
    int field_30;
};

struct Object_4_10 {
    unsigned char reserved_0[0x58];
    struct Object_4_10_58 *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Drone_Suspicious {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

int CanActivate__16Drone_Suspicious(struct Drone_Suspicious *object)
{
    return (unsigned int) (object->field_4->field_10->field_58->field_30 - 1) < 2U;
}
