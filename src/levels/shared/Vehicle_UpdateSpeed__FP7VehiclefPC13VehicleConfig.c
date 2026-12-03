struct Object {
    unsigned char reserved_0[0x2C];
    float field_2c;
    float field_30;
};

struct Operand {
    unsigned char reserved_0[0x8];
    float field_8;
    unsigned char reserved_c[0xC];
    float field_18;
};

void Vehicle_UpdateSpeed__FP7VehiclefPC13VehicleConfig(struct Object *object, struct Operand *operand, float argument_3)
{
    float value_1;
    float value_2;
    float value_3;
    float value_4;
    float value_5;

    value_4 = operand->field_8;
    value_1 = object->field_2c - argument_3;
    value_5 = operand->field_18;
    value_3 = (object->field_30 + (value_1 * value_4)) * value_5;
    value_2 = value_3 + (value_1 * value_5);
    object->field_2c = (float) (value_2 + argument_3);
    object->field_30 = (float) (value_3 - (value_2 * value_4));
}
