struct Object {
    unsigned char reserved_0[0x104];
    int field_104;
};

int func_001485C0(struct Object *object, int *argument_2)
{
    if (object->field_104 & 4) {
        *argument_2 = 1;
    } else {
        *argument_2 = 0;
    }
    return 0;
}
