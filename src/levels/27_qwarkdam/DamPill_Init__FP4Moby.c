struct MobyData {
    unsigned char reserved_0[0x40];
    int field_40;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
    unsigned char reserved_5c[0x8];
    int field_64;
};

int DamPill_Init__FP4Moby(struct Moby *object)
{
    object->field_64 = (int) (object->field_64 | 0x20);
    object->field_58->field_40 = 0;
    return 1;
}
