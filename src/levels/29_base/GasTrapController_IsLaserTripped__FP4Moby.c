struct Object_40 {
    unsigned char reserved_0[0x30];
    int field_30;
};

struct Moby {
    unsigned char reserved_0[0x40];
    struct Object_40 *field_40;
    unsigned char reserved_44[0x1];
    unsigned char field_45;
    unsigned char reserved_46[0x1E];
    unsigned char field_64;
};

int GasTrapController_IsLaserTripped__FP4Moby(struct Moby *object)
{
    if (object->field_40->field_30 == 0xBAA79360) {
        return object->field_45 == 1;
    }
    return (object->field_64 ^ 1) & 1;
}
