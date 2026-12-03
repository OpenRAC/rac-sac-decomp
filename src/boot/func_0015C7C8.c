struct Object {
    unsigned char reserved_0[0x97C];
    int field_97c;
    int field_980;
};

int func_0015C7C8(struct Object *object, int *argument_2, int *argument_3)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_97c;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_980;
    }
    return 0;
}
