struct MobyData {
    unsigned char reserved_0[0x9C];
    float field_9c;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

void ArenaLizardThug_ModAccuracy__FP4Mobyb(struct Moby *object, int argument_2)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    if (argument_2 != 0) {
        object_1->field_9c = (float) (object_1->field_9c + 1.0f);
    }
}
