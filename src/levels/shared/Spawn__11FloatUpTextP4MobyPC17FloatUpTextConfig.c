struct Object {
    unsigned char reserved_0[0xC];
    unsigned int *field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned int field_18;
};

void Spawn__11FloatUpTextP4MobyPC17FloatUpTextConfig(struct Object *object, unsigned int argument_2, unsigned int *argument_3)
{
    object->field_18 = argument_2;
    object->field_c = argument_3;
    object->field_14 = *argument_3;
    object->field_10 = argument_3[1];
    return;
}
