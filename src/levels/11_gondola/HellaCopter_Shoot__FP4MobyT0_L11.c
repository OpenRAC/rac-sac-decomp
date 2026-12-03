struct MobyData {
    unsigned char reserved_0[0x28];
    int field_28;
    unsigned char reserved_2c[0x2];
    unsigned char field_2e;
};

struct Moby {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
    unsigned char reserved_46[0x12];
    struct MobyData *field_58;
};

void HellaCopter_Shoot__FP4MobyT0(struct Moby *object, int argument_2)
{
    struct MobyData *object_1;

    object_1 = object->field_58;
    if (object->field_45 != 3) {
        object_1->field_28 = argument_2;
        object_1->field_2e = (unsigned char) object->field_45;
        object->field_45 = 3U;
    }
}
