struct Object {
    float field_0;
    float field_4;
    float field_8;
};

struct Operand {
    float field_0;
    float field_4;
    float field_8;
    unsigned char reserved_c[0xC];
    float field_18;
    float field_1c;
    float field_20;
};

struct Output {
    float field_0;
    float field_4;
};

void func_00109B60(struct Object *object, struct Operand *operand, struct Output *output)
{
    object->field_0 = (float) ((output->field_0 * operand->field_0) + (output->field_4 * operand->field_18));
    object->field_4 = (float) ((output->field_0 * operand->field_4) + (output->field_4 * operand->field_1c));
    object->field_8 = (float) ((output->field_0 * operand->field_8) + (output->field_4 * operand->field_20));
}
