struct Object_48_BC {
    unsigned char reserved_0[0x2C];
    int field_2c;
};

struct Object_48 {
    unsigned char reserved_0[0xBC];
    struct Object_48_BC *field_bc;
};

struct Moby {
    unsigned char reserved_0[0x48];
    struct Object_48 *field_48;
};

int MOBY_GetMobyAnimLoopCount__FPC4Moby(struct Moby *object)
{
    struct Object_48_BC *object_2;
    struct Object_48 *object_1;

    object_1 = object->field_48;
    if (object_1 != 0) {
        object_2 = object_1->field_bc;
        if (object_2 != 0) {
            return object_2->field_2c;
        }
    }
    return 0;
}
