struct MobyData {
    unsigned char reserved_0[0x8];
    float field_8;
    float field_c;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

int DamLeak_IsLeaking__FP4Moby(struct Moby *object)
{
    int value_1;
    struct MobyData *object_1;

    object_1 = object->field_58;
    value_1 = 0;
    if ((object_1->field_8 <= 0.0f) && (object_1->field_c <= 0.0f)) {
        value_1 = 1;
    }
    return value_1;
}
