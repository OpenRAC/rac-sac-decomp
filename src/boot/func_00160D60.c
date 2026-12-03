struct Object {
    unsigned char reserved_0[0x4];
    unsigned int field_4;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
};

struct Object *func_00160D60(struct Object *object)
{
    object->field_14 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_c = 0;
    object->field_10 = 0;
    return object;
}
