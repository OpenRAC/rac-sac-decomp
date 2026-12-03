struct Object {
    unsigned char reserved_0[0xB0];
    float field_b0;
};

void RATCHET_JumpApplyGrav__FP7RATCHETf(struct Object *object, float argument_2)
{
    float value_1;

    value_1 = object->field_b0 + argument_2;
    object->field_b0 = value_1;
    if (value_1 < -0.38f) {
        object->field_b0 = -0.38f;
    }
}
