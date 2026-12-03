struct Object {
    unsigned char reserved_0[0x44];
    float field_44;
    float field_48;
};

int func_0013DE08(struct Object *object, float *argument_2, float *argument_3)
{
    if (argument_2 != 0) {
        *argument_2 = object->field_44;
    }
    if (argument_3 != 0) {
        *argument_3 = object->field_48;
    }
    return 0;
}
