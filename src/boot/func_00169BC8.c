struct Object {
    unsigned char reserved_0[0x18];
    unsigned int field_18;
    unsigned char reserved_1c[0x180];
    unsigned int field_19c;
};

int func_00169BC8(struct Object *object, unsigned int argument_2)
{
    unsigned int value_1;

    value_1 = object->field_18;
    object->field_19c = argument_2;
    if (value_1 < argument_2) {
        object->field_19c = value_1;
    }
    return 0;
}
