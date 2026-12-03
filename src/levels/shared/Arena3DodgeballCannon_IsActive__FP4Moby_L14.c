struct MobyData {
    unsigned char reserved_0[0x18];
    float field_18;
    unsigned char field_1c;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

int Arena3DodgeballCannon_IsActive__FP4Moby(struct Moby *object)
{
    int value_1;
    struct MobyData *object_1;

    object_1 = object->field_58;
    value_1 = 0;
    if ((object_1->field_1c != 0) && (object_1->field_18 != 0.0f)) {
        value_1 = 1;
    }
    return value_1;
}
