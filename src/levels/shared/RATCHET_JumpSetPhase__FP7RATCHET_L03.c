struct Object {
    unsigned char reserved_0[0xB0];
    float field_b0;
    unsigned char reserved_b4[0xA54];
    int field_b08;
};

void RATCHET_JumpSetPhase__FP7RATCHET(struct Object *object)
{
    if ((object->field_b08 == 1) && (object->field_b0 < 0.0f)) {
        object->field_b08 = 2;
    }
}
