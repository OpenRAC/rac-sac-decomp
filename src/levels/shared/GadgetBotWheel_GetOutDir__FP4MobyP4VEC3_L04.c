struct Moby {
    float field_0;
    float field_4;
    float field_8;
};

struct Operand {
    float field_0;
    float field_4;
    float field_8;
};

void GadgetBotWheel_GetOutDir__FP4MobyP4VEC3(struct Moby *object, struct Operand *operand)
{
    operand->field_0 = (float) -object->field_0;
    operand->field_4 = (float) -object->field_4;
    operand->field_8 = (float) -object->field_8;
}
