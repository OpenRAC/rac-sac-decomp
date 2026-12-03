struct Object {
    unsigned char reserved_0[0x520];
    int field_520;
    int field_524;
};

int func_0015C6B8(struct Object *object, int *argument_2, int *argument_3)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_524;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_520;
    }
    return 0;
}
