

struct Object_4_10 {
    unsigned char reserved_0[0x98];
    int field_98;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Data_26C0B0 {
    unsigned char reserved_0[0x42];
    unsigned short field_42;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

extern struct Data_26C0B0 *D_L11_26C0B0;

int CanActivate__9QwarkJump(struct Object *object)
{
    int value_1;

    value_1 = object->field_4->field_10->field_98;
    if ((value_1 & 0x80) || ((D_L11_26C0B0->field_42 != 0) && (value_1 & 0x100))) {
        return 1;
    }
    return 0;
}
