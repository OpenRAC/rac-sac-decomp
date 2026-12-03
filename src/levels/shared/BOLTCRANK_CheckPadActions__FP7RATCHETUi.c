struct Object {
    unsigned char reserved_0[0xAB6];
    short field_ab6;
};

int BOLTCRANK_CheckPadActions__FP7RATCHETUi(struct Object *object, int argument_2)
{
    if (argument_2 & 0x20) {
        object->field_ab6 = 9;
        return 1;
    }
    if (argument_2 & 0x10) {
        object->field_ab6 = 0;
        return 1;
    }
    return 0;
}
