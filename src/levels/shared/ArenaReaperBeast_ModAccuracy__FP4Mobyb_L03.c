struct MobyData {
    unsigned char reserved_0[0x48];
    float field_48;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

void ArenaReaperBeast_ModAccuracy__FP4Mobyb(struct Moby *object, int argument_2)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    if (argument_2 != 0) {
        object_1->field_48 = (float) (object_1->field_48 + 0.2f);
    }
}
