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
};

int Contains__C8ApeAABoxRC5AVec3(struct ApeAABox *object, struct Operand *operand)
{
    float value_1;
    float value_2;
    float value_3;
    int value_4;

    value_1 = operand->field_0;
    value_4 = 0;
    if ((object->field_0 <= value_1) && (value_1 <= object->field_10)) {
        value_2 = operand->field_4;
        if ((object->field_4 <= value_2) && (value_2 <= object->field_14)) {
            value_3 = operand->field_8;
            if (object->field_8 <= value_3) {
                value_4 = 1;
                if (!(value_3 <= object->field_18)) {
                    value_4 = 0;
                }
            }
        }
    }
    return value_4;
}
