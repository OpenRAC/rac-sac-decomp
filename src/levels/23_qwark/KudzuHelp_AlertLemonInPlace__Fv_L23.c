

struct Data_20C580_C_58 {
    unsigned char reserved_0[0x4];
    int field_4;
    signed char field_8;
    unsigned char field_9;
};

struct Data_20C580_C {
    unsigned char reserved_0[0x58];
    struct Data_20C580_C_58 *field_58;
};

struct Data_20C580 {
    unsigned char reserved_0[0xC];
    struct Data_20C580_C *field_c;
};

extern struct Data_20C580 *D_L23_20C580;

void KudzuHelp_AlertLemonInPlace__Fv(void)
{
    struct Data_20C580_C_58 *object_1;

    if (D_L23_20C580 != 0) {
        object_1 = D_L23_20C580->field_c->field_58;
        object_1->field_8 = 1;
        object_1->field_4 = 0;
        object_1->field_9 = (unsigned char) (object_1->field_9 + 1);
    }
}
