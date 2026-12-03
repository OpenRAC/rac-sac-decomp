struct MobyData {
    int field_0;
    int field_4;
    int field_8;
    unsigned char reserved_c[0x4];
    int field_10;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
    unsigned char reserved_5c[0x14];
    int field_70;
};

int Lvl08Thorns_Init__FP4Moby(struct Moby *object)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    object_1->field_0 = 0;
    object_1->field_4 = 0;
    object_1->field_8 = 0;
    object->field_70 = 0;
    object_1->field_10 = 0;
    return 1;
}
