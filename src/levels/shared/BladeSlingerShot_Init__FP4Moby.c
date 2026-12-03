extern unsigned char D_L16_28FEB8[];

struct Object_58 {
    unsigned char reserved_0[0x4];
    unsigned char *field_4;
    unsigned char reserved_8[0xC];
    float field_14;
    float field_18;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

int BladeSlingerShot_Init__FP4Moby(struct Object *object)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    if (object_1 != 0) {
        object_1->field_4 = D_L16_28FEB8;
    }
    object_1->field_14 = 3.0f;
    object_1->field_18 = 1.0f;
    return 1;
}
