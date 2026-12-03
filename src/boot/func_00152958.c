struct Object {
    unsigned char reserved_0[0x78];
    int field_78;
    int field_7c;
};

int func_00152958(struct Object *object, int *argument_2, int *argument_3)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_78;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_7c;
    }
    return 0;
}
