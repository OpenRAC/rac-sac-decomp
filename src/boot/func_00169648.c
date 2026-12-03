struct Object {
    unsigned char reserved_0[0x10];
    int field_10;
    int field_14;
    unsigned int field_18;
    unsigned char reserved_1c[0x154];
    int field_170;
};

int func_00169648(struct Object *object, int argument_2)
{
    int value_1;
    unsigned int value_2;

    value_1 = object->field_14;
    value_2 = object->field_18;
    object->field_170 = argument_2;
    object->field_10 = value_1;
    if (value_2 < (unsigned int) (argument_2 + value_1)) {
        object->field_10 = (int) (value_2 - argument_2);
    }
    return 0;
}
