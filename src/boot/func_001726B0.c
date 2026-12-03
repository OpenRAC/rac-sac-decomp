struct Object {
    unsigned char reserved_0[0x20];
    int field_20;
};

int func_001726B0(struct Object *object, int *argument_2)
{
    if (argument_2 != 0) {
        *argument_2 = ((int) object->field_20 >> 0xD) & 1;
    }
    return 0;
}
