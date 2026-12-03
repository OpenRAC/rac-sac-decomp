struct Object_48 {
    unsigned char reserved_0[0xC4];
    int field_c4;
    unsigned char reserved_c8[0x4];
    int *field_cc;
};

struct Moby {
    unsigned char reserved_0[0x48];
    struct Object_48 *field_48;
};

int MOBY_GetMobyGDEAnim__FPC4Moby(struct Moby *object)
{
    int *value_1;
    struct Object_48 *object_1;

    object_1 = object->field_48;
    if (object_1 != 0) {
        value_1 = object_1->field_cc;
        if (value_1 != 0) {
            return *value_1 + (object_1->field_c4 << 6);
        }
    }
    return 0;
}
