struct LedgeGrab {
    unsigned char reserved_0[0x2C];
    float field_2c;
};

void Timestep__9LedgeGrabf(struct LedgeGrab *object)
{
    float value_1;

    value_1 = object->field_2c;
    if (value_1 > 0.0f) {
        object->field_2c = (float) (value_1 - 1.0f);
    }
}
