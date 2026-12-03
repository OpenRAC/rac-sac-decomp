struct Object_0 {
    unsigned char reserved_0[0x10];
    int field_10;
    unsigned char reserved_14[0x4];
    int field_18;
};

struct Object {
    struct Object_0 *field_0;
    int field_4;
};

int func_00194DF8(struct Object *object)
{
    struct Object_0 *object_1;

    object_1 = object->field_0;
    if ((object_1 == 0) || (object->field_4 != object_1->field_18) || !(object_1->field_10 & 1)) {
        return 0;
    }
    return 1;
}
