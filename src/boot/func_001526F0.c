struct Object {
    unsigned char reserved_0[0x44];
    float field_44;
    float field_48;
    float field_4c;
    int field_50;
};

int func_001526F0(struct Object *object, float *argument_2, float *argument_3, float *argument_4, int *argument_5)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_48;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_44;
    }
    if (argument_4 != 0) {
        *argument_4 = object->field_4c;
    }
    if (argument_5 != 0) {
        *argument_5 = object->field_50;
    }
    return 0;
}
