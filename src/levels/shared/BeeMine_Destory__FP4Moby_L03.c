struct MobyData {
    unsigned char reserved_0[0x2FF];
    unsigned char field_2ff;
};

struct Moby {
    unsigned char reserved_0[0x45];
    signed char field_45;
    unsigned char reserved_46[0x12];
    struct MobyData *field_58;
};

void BeeMine_Destory__FP4Moby(struct Moby *object)
{
    if (object->field_58->field_2ff != 0) {
        object->field_45 = 7;
        return;
    }
    object->field_45 = 6;
}
