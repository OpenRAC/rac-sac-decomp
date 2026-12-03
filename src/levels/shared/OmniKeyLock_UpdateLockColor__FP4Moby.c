struct MobyData {
    unsigned char reserved_0[0xC];
    unsigned char field_c;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
    unsigned char reserved_5c[0x10];
    int field_6c;
};

void OmniKeyLock_UpdateLockColor__FP4Moby(struct Moby *object)
{
    object->field_6c = (int) ((object->field_58->field_c != 0) ? 0xFF33DF10 : 0xFF3310DF);
}
