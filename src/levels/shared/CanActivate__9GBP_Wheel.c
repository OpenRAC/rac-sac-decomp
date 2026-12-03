extern int D_L04_289A14;

struct Object_4 {
    unsigned char reserved_0[0x10];
    int field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

int CanActivate__9GBP_Wheel(struct Object *object)
{
    return object->field_4->field_10 == D_L04_289A14;
}
