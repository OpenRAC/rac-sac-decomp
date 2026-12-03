struct Object_4_C {
    unsigned char reserved_0[0x30];
    float field_30;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
};

struct GBP_Wheel {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

float GetSpeed__9GBP_Wheel(struct GBP_Wheel *object)
{
    float value_1;

    value_1 = object->field_4->field_c->field_30;
    if (fabsf(value_1) <= 0.2f) {
        value_1 = 0.0f;
    }
    return value_1;
}
