

struct Data_27CB30 {
    unsigned char reserved_0[0x42];
    unsigned short field_42;
};

struct Object {
    unsigned char reserved_0[0xAB4];
    short field_ab4;
    unsigned char reserved_ab6[0x2A];
    int field_ae0;
    unsigned char reserved_ae4[0x8];
    float field_aec;
    unsigned char reserved_af0[0x18];
    int field_b08;
    unsigned char reserved_b0c[0x174];
    int field_c80;
};

extern struct Data_27CB30 *D_L03_27CB30;

int LEDGEGRAB_CheckPadActions__FP7RATCHETUi(struct Object *object, int argument_2)
{
    if (argument_2 & 0x10) {
        object->field_ab4 = 4;
        object->field_aec = 15.0f;
        object->field_b08 = 2;
        object->field_ae0 = 0;
        return 1;
    }
    if ((argument_2 & 0x80) || ((D_L03_27CB30->field_42 != 0) && (argument_2 & 0x100))) {
        object->field_c80 = 5;
        return 1;
    }
    return 0;
}
