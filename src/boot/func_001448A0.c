struct Object {
    unsigned char reserved_0[0x1A0];
    int field_1a0;
    int field_1a4;
};

int func_001448A0(struct Object *object, int *argument_2, int *argument_3)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_1a0;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_1a4;
    }
    return 0;
}
