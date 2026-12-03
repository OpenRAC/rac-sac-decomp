extern unsigned char D_L01_284428[];

struct Object_58 {
    int field_0;
    int field_4;
    unsigned char *field_8;
    unsigned char reserved_c[0xC];
    int field_18;
    float field_1c;
    float field_20;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

int HoloMonocleMark_Init__FP4Moby(struct Object *object)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    if (object_1 != 0) {
        object_1->field_0 = 0;
        object_1->field_4 = 0;
        object_1->field_8 = D_L01_284428;
    }
    object_1->field_1c = 0.02f;
    object_1->field_20 = 1.0f;
    object_1->field_18 = 0;
    return 1;
}
