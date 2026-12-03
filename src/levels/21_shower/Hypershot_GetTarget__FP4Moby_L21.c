struct Object_40 {
    unsigned char reserved_0[0x30];
    int field_30;
};

struct MobyData {
    unsigned char reserved_0[0x4];
    int field_4;
};

struct Moby {
    unsigned char reserved_0[0x40];
    struct Object_40 *field_40;
    unsigned char reserved_44[0x14];
    struct MobyData *field_58;
};

int Hypershot_GetTarget__FP4Moby(struct Moby *object)
{
    if (object->field_40->field_30 == 0x4B6F098C) {
        return object->field_58->field_4;
    }
    return 0;
}
