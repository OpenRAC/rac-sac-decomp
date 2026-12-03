struct Object {
    unsigned char reserved_0[0xC];
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned int field_18;
    unsigned int field_1c;
    unsigned int field_20;
};

void Init__10BasicChasePC16BasicChaseConfigP8NavigateP5StateP4MobyPUc(struct Object *object, unsigned int argument_2, unsigned int argument_3, unsigned int argument_4, unsigned int argument_5, unsigned int argument_6)
{
    object->field_20 = argument_6;
    object->field_10 = argument_2;
    object->field_c = argument_3;
    object->field_18 = argument_4;
    object->field_1c = argument_5;
    object->field_14 = 0;
    return;
}
