struct Object_4_C_4 {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

struct Object_4_C {
    int field_0;
    struct Object_4_C_4 *field_4;
    int field_8;
};

struct Object_4_10 {
    unsigned char reserved_0[0x74];
    unsigned short field_74;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
    struct Object_4_10 *field_10;
};

struct TangleVineTrap {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Update__14TangleVineTrapf(struct TangleVineTrap *object)
{
    struct Object_4_10 *object_2;
    struct Object_4_C *object_1;

    object_1 = object->field_4->field_c;
    if ((object_1->field_0 == 0) && ((object_1->field_4->field_45 ^ 2) == 0)) {
        object_1->field_0 = 1;
        object_2 = object->field_4->field_10;
        object_1->field_8 = (int) object_2->field_74;
        object_2->field_74 = 0xFFFFU;
    }
}
