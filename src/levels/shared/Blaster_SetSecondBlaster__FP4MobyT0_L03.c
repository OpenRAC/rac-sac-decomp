struct Object_40 {
    unsigned char reserved_0[0x30];
    int field_30;
};

struct MobyData {
    unsigned char reserved_0[0xC];
    int field_c;
};

struct Moby {
    unsigned char reserved_0[0x40];
    struct Object_40 *field_40;
    unsigned char reserved_44[0x14];
    struct MobyData *field_58;
};

void Blaster_SetSecondBlaster__FP4MobyT0(struct Moby *object, int argument_2)
{
    if (object->field_40->field_30 == 0xE997AD78) {
        object->field_58->field_c = argument_2;
    }
}
