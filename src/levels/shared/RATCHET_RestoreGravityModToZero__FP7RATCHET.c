struct Object {
    unsigned char reserved_0[0xAE4];
    float field_ae4;
    unsigned char reserved_ae8[0x20];
    int field_b08;
};

void RATCHET_RestoreGravityModToZero__FP7RATCHET(struct Object *object)
{
    float value_1;
    float value_2;

    if (object->field_b08 == 2) {
        value_2 = object->field_ae4;
        if (value_2 > 0.0f) {
            value_1 = value_2 - 0.001f;
            object->field_ae4 = value_1;
            if (value_1 < 0.0f) {
                object->field_ae4 = 0.0f;
            }
        }
    }
}
