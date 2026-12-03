struct Object {
    unsigned char reserved_0[0x2BC];
    float field_2bc;
    unsigned char reserved_2c0[0x7F4];
    short field_ab4;
    short field_ab6;
    unsigned char reserved_ab8[0x2];
    unsigned short field_aba;
};

void SWIM_GetHit__FP7RATCHET(struct Object *object)
{
    if (((unsigned int) (object->field_aba - 2) >= 2U) && ((object->field_ab4 != 4) || (object->field_2bc == 0.0f))) {
        object->field_ab6 = 0x12;
    }
}
