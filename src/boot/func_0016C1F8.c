struct Object {
    unsigned char reserved_0[0x114];
    int field_114;
    unsigned char reserved_118[0xC];
    int field_124;
    unsigned char reserved_128[0x100];
    int field_228;
};

int func_0016C1F8(struct Object *object, int *argument_2, int *argument_3, int *argument_4)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_124;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_228;
    }
    if (argument_4 != 0) {
        *argument_4 = object->field_114;
    }
    return 0;
}
