struct MobyData {
    unsigned char reserved_0[0x48];
    int field_48;
    unsigned char reserved_4c[0xCC];
    signed char field_118;
    signed char field_119;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

void Arena3SentryTurret_TurnOff__FP4Moby(struct Moby *object)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    object_1->field_48 = 3;
    object_1->field_119 = 1;
    object_1->field_118 = 0;
}
