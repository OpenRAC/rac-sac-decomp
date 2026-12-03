struct Object {
    float field_0;
    float field_4;
    float field_8;
};

struct Operand {
    float field_0;
    float field_4;
    float field_8;
};

struct Output {
    float field_0;
    float field_4;
    float field_8;
};

void func_0010A3A0(struct Object *object, struct Operand *operand, struct Output *output)
{
    float value_1;
    float value_2;
    float value_3;
    float value_4;
    float value_5;

    value_4 = output->field_0;
    value_1 = 2.0f * ((operand->field_0 * value_4) + (operand->field_4 * output->field_4) + (operand->field_8 * output->field_8));
    value_5 = value_1 * value_4;
    object->field_0 = value_5;
    value_3 = value_1 * output->field_4;
    object->field_4 = value_3;
    value_2 = value_1 * output->field_8;
    object->field_8 = value_2;
    object->field_0 = (float) (operand->field_0 - value_5);
    object->field_4 = (float) (operand->field_4 - value_3);
    object->field_8 = (float) (operand->field_8 - value_2);
}
