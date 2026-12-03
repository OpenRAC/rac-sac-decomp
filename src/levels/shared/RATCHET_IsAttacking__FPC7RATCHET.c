struct Object {
    unsigned char reserved_0[0xAB4];
    unsigned short field_ab4;
};

int RATCHET_IsAttacking__FPC7RATCHET(struct Object *object)
{
    int value_1;
    unsigned short value_2;

    value_2 = object->field_ab4;
    value_1 = 0;
    if (((unsigned int) (value_2 - 9) < 3U) || ((short) value_2 == 0xE) || ((short) value_2 == 0xF) || ((short) value_2 == 0x10) || ((short) value_2 == 0x11) || ((short) value_2 == 0x20) || ((short) value_2 == 0x15) || ((short) value_2 == 0x1C) || ((short) value_2 == 0x31) || ((short) value_2 == 0x37) || ((short) value_2 == 0x36) || ((short) value_2 == 0x3D) || ((short) value_2 == 0x3E) || ((short) value_2 == 0x41) || ((short) value_2 == 0x42) || ((short) value_2 == 0x44) || ((short) value_2 == 0x45) || ((short) value_2 == 0x46) || ((short) value_2 == 0x47) || ((short) value_2 == 0x48) || ((short) value_2 == 0x49) || ((short) value_2 == 0x4A) || ((short) value_2 == 0x4B) || ((short) value_2 == 0x4C)) {
        value_1 = 1;
    }
    return value_1;
}
