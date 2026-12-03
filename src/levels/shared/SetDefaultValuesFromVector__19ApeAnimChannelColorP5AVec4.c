struct ApeAnimChannelColor {
    unsigned char reserved_0[0x40];
    float field_40;
    float field_44;
    float field_48;
    float field_4c;
};

struct Operand {
    float field_0;
    float field_4;
    float field_8;
};

void SetDefaultValuesFromVector__19ApeAnimChannelColorP5AVec4(struct ApeAnimChannelColor *object, struct Operand *operand)
{
    object->field_40 = (float) operand->field_0;
    object->field_44 = (float) operand->field_4;
    object->field_48 = (float) operand->field_8;
    object->field_4c = (float) operand->field_8;
}
