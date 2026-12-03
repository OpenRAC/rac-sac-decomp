struct Object {
    unsigned char reserved_0[0x58];
    float field_58;
    float field_5c;
    float field_60;
};

int func_00152778(struct Object *object, float *argument_2, float *argument_3, float *argument_4)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_58;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_5c;
    }
    if (argument_4 != 0) {
        *argument_4 = object->field_60;
    }
    return 0;
}
