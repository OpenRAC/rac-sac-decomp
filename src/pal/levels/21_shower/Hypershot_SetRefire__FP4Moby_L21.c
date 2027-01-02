struct Object_40 {
    unsigned char reserved_0[0x30];
    int field_30;
};

struct MobyData {
    unsigned char reserved_0[0x8];
    float field_8;
    int field_c;
};

struct Moby {
    unsigned char reserved_0[0x40];
    struct Object_40 *field_40;
    unsigned char reserved_44[0x14];
    struct MobyData *field_58;
};

void Hypershot_SetRefire__FP4Moby(struct Moby *object)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    if (object->field_40->field_30 == 0x4B6F098C) {
        object_1->field_c = 1;
        object_1->field_8 = 30.0f * (1.0f / 25.0f);
    }
}
