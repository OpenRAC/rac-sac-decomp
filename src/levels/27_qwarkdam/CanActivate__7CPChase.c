struct Object_4_10 {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct CPChase {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

int CanActivate__7CPChase(struct CPChase *object)
{
    int value_1;
    unsigned char value_2;

    value_2 = object->field_4->field_10->field_45;
    value_1 = 0;
    if ((value_2 == 0) || (value_2 == 3)) {
        value_1 = 1;
    }
    return value_1;
}
