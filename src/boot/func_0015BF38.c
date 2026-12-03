struct Object {
    unsigned char reserved_0[0x6FC];
    float field_6fc;
    float field_700;
    float field_704;
};

int func_0015BF38(struct Object *object, float *argument_2, float *argument_3, float *argument_4)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_704;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_6fc;
    }
    if (argument_4 != 0) {
        *argument_4 = object->field_700;
    }
    return 0;
}
