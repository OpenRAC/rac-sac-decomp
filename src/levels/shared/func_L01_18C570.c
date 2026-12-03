

struct Data_27DEAC {
    unsigned char reserved_0[0x38];
    float field_38;
    float field_3c;
    float field_40;
    float field_44;
    float field_48;
    float field_4c;
};

struct Object {
    float field_0;
    float field_4;
    float field_8;
};

extern struct Data_27DEAC *D_L01_27DEAC;

int func_L01_18C570(struct Object *object)
{
    float value_1;
    float value_2;
    float value_3;
    int value_4;

    value_3 = object->field_0;
    value_4 = 0;
    if (value_3 < D_L01_27DEAC->field_38) {
        value_4 = 1;
    }
    value_2 = object->field_4;
    if (value_2 < D_L01_27DEAC->field_3c) {
        value_4 |= 2;
    }
    value_1 = object->field_8;
    if (value_1 < D_L01_27DEAC->field_40) {
        value_4 |= 4;
    }
    if (D_L01_27DEAC->field_44 < value_3) {
        value_4 |= 8;
    }
    if (D_L01_27DEAC->field_48 < value_2) {
        value_4 |= 0x10;
    }
    if (D_L01_27DEAC->field_4c < value_1) {
        value_4 |= 0x20;
    }
    return value_4;
}
