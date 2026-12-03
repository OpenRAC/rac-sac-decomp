struct Object {
    unsigned char reserved_0[0x14];
    int field_14;
};

int func_0014E678(struct Object *object, int argument_2)
{
    object->field_14 = argument_2;
    return 0;
}
