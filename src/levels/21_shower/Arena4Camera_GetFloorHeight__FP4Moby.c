struct MobyData {
    unsigned char reserved_0[0x160];
    float field_160;
};

struct Moby {
    unsigned char reserved_0[0x34];
    float field_34;
    unsigned char reserved_38[0x20];
    struct MobyData *field_58;
};

float Arena4Camera_GetFloorHeight__FP4Moby(struct Moby *object)
{
    return (object->field_34 - 3.0f) - (object->field_58->field_160 * 0.075f);
}
