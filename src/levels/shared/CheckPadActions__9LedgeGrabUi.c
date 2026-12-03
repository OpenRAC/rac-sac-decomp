

struct Object_4_C {
    unsigned char reserved_0[0x14];
    int field_14;
};

struct Object_4_10 {
    unsigned char reserved_0[0xB0];
    int field_b0;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
    struct Object_4_10 *field_10;
};

struct Data_2535B0 {
    unsigned char reserved_0[0x42];
    unsigned short field_42;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

extern struct Data_2535B0 *D_L01_2535B0;

int CheckPadActions__9LedgeGrabUi(struct Object *object, int argument_2)
{
    if (argument_2 & 0x10) {
        object->field_4->field_c->field_14 = 7;
        object->field_4->field_10->field_b0 = 0;
        return 1;
    }
    if ((argument_2 & 0x80) || ((D_L01_2535B0->field_42 != 0) && (argument_2 & 0x100))) {
        object->field_4->field_c->field_14 = 5;
        return 1;
    }
    return 0;
}
