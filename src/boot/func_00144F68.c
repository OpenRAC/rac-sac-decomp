struct Object_90 {
    unsigned char reserved_0[0x58];
    float field_58;
};

struct Object {
    unsigned char reserved_0[0x90];
    struct Object_90 *field_90;
    unsigned char reserved_94[0x3C];
    float field_d0;
    unsigned char reserved_d4[0x70];
    float field_144;
    unsigned char reserved_148[0x64];
    float field_1ac;
};

int func_00144F68(struct Object *object, float *argument_2)
{
    float value_1;

    value_1 = object->field_1ac;
    *argument_2 = object->field_d0 * object->field_90->field_58 * ((1.0f - value_1) + (object->field_144 * value_1));
    return 0;
}
