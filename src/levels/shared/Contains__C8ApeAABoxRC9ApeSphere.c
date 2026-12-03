struct ApeAABox {
    float field_0;
    float field_4;
    float field_8;
    unsigned char reserved_c[0x4];
    float field_10;
    float field_14;
    float field_18;
};

struct Operand {
    float field_0;
    float field_4;
    float field_8;
    float field_c;
};

int Contains__C8ApeAABoxRC9ApeSphere(struct ApeAABox *object, struct Operand *operand)
{
    float value_1;
    float value_2;
    float value_3;
    float value_4;
    int value_5;

    value_1 = operand->field_c;
    value_2 = operand->field_0;
    value_5 = 0;
    if ((object->field_0 <= (value_2 - value_1)) && ((value_2 + value_1) <= object->field_10)) {
        value_3 = operand->field_4;
        if ((object->field_4 <= (value_3 - value_1)) && ((value_3 + value_1) <= object->field_14)) {
            value_4 = operand->field_8;
            if (object->field_8 <= (value_4 - value_1)) {
                value_5 = 1;
                if (!((value_4 + value_1) <= object->field_18)) {
                    value_5 = 0;
                }
            }
        }
    }
    return value_5;
}
