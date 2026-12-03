

struct Data_26C178_58 {
    unsigned char reserved_0[0x14];
    int field_14;
};

struct Data_26C178 {
    unsigned char reserved_0[0x58];
    struct Data_26C178_58 *field_58;
    unsigned char reserved_5c[0x8];
    int field_64;
};

extern struct Data_26C178 *D_L01_26C178;

int HoloMonocleMark_GetMark__Fv(void)
{
    if (D_L01_26C178->field_64 & 1) {
        return D_L01_26C178->field_58->field_14;
    }
    return 0;
}
