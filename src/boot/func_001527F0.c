struct Object {
    unsigned char reserved_0[0x64];
    float field_64;
    float field_68;
};

int func_001527F0(struct Object *object, float *argument_2, float *argument_3)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_64;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_68;
    }
    return 0;
}
