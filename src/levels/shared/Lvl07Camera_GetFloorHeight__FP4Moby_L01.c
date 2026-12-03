struct MobyData {
    unsigned char reserved_0[0x17C];
    float field_17c;
};

struct Moby {
    unsigned char reserved_0[0x34];
    float field_34;
    unsigned char reserved_38[0x20];
    struct MobyData *field_58;
};

float Lvl07Camera_GetFloorHeight__FP4Moby(struct Moby *object)
{
    return (object->field_34 - 1.0f) - (object->field_58->field_17c * 0.075f);
}
