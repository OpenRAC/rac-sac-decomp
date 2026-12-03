struct Object {
    unsigned char reserved_0[0x174];
    int field_174;
    unsigned char reserved_178[0xC];
    int field_184;
};

int func_00168D28(struct Object *object, int *argument_2, int *argument_3)
{
    if (argument_2 != 0) {
        *argument_2 = ((int) object->field_184 >> 4) & 1;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_174;
    }
    return 0;
}
