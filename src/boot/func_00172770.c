struct Object_8 {
    unsigned char reserved_0[0x8];
    int field_8;
};

struct Object {
    unsigned char reserved_0[0x8];
    struct Object_8 *field_8;
    unsigned char reserved_c[0x1C];
    int field_28;
};

int func_00172770(struct Object *object)
{
    struct Object_8 *object_1;

    object_1 = object->field_8;
    object->field_28 = 0;
    if (object_1 != 0) {
        object_1->field_8 = (int) (object_1->field_8 + 1);
    }
    return 0;
}
