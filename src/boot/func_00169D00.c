struct Object {
    unsigned char reserved_0[0x10];
    unsigned int field_10;
    unsigned char reserved_14[0x188];
    unsigned int field_19c;
};

int func_00169D00(struct Object *object, unsigned int argument_2)
{
    unsigned int value_1;

    value_1 = object->field_10;
    object->field_19c = argument_2;
    if (value_1 < argument_2) {
        object->field_19c = value_1;
    }
    return 0;
}
