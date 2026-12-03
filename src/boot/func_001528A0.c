struct Object {
    unsigned char reserved_0[0x6C];
    float field_6c;
    float field_70;
    float field_74;
};

int func_001528A0(struct Object *object, float *argument_2, float *argument_3, float *argument_4)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_6c;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_70;
    }
    if (argument_4 != 0) {
        *argument_4 = object->field_74;
    }
    return 0;
}
