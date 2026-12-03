struct MobyData {
    unsigned char reserved_0[0x1A0];
    int field_1a0;
};

struct Moby {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x12];
    struct MobyData *field_58;
    unsigned char reserved_5c[0x14];
    float field_70;
};

int FlameWall_Init__FP4Moby(struct Moby *object)
{
    object->field_70 = 9.0f;
    object->field_45 = 0;
    object->field_58->field_1a0 = 0;
    return 1;
}
