struct StrafeController {
    unsigned char reserved_0[0x2C];
    int field_2c;
    int field_30;
    unsigned char reserved_34[0x4];
    int field_38;
};

void Timestep__16StrafeControllerf(struct StrafeController *object)
{
    int value_1;
    int value_2;

    value_1 = object->field_2c;
    if (value_1 > 0) {
        object->field_2c = (int) (value_1 - 1);
    }
    value_2 = object->field_30;
    if (value_2 > 0) {
        object->field_30 = (int) (value_2 - 1);
    }
    if (object->field_38 > 0) {
        object->field_2c = (int) (object->field_2c - 1);
    }
}
