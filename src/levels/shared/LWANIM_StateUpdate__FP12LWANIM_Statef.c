struct Object {
    unsigned char reserved_0[0x10];
    float field_10;
    unsigned char reserved_14[0x4];
    float field_18;
};

void LWANIM_StateUpdate__FP12LWANIM_Statef(struct Object *object, float argument_2)
{
    float value_1;
    float value_2;

    value_2 = object->field_18;
    value_1 = object->field_10 + argument_2;
    object->field_10 = value_1;
    if (value_2 <= value_1) {
        object->field_10 = (float) (value_1 - value_2);
    }
}
