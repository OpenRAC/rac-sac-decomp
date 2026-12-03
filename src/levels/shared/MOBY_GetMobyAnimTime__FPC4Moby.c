struct Object_48_BC {
    unsigned char reserved_0[0x38];
    float field_38;
};

struct Object_48 {
    unsigned char reserved_0[0xBC];
    struct Object_48_BC *field_bc;
};

struct Moby {
    unsigned char reserved_0[0x48];
    struct Object_48 *field_48;
};

float MOBY_GetMobyAnimTime__FPC4Moby(struct Moby *object)
{
    float value_1;
    struct Object_48 *object_1;
    struct Object_48_BC *object_2;

    object_1 = object->field_48;
    value_1 = 0.0f;
    if (object_1 != 0) {
        object_2 = object_1->field_bc;
        if (object_2 != 0) {
            value_1 = object_2->field_38;
        }
    }
    return value_1;
}
