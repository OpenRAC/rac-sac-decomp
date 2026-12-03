extern int D_L18_214204;

struct Data_214200_C_58 {
    unsigned char reserved_0[0xC];
    int field_c;
};

struct Data_214200_C {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
    unsigned char reserved_46[0x12];
    struct Data_214200_C_58 *field_58;
};

struct Data_214200 {
    unsigned char reserved_0[0xC];
    struct Data_214200_C *field_c;
};

extern struct Data_214200 *D_L18_214200;

int OperaController_EndVerse__Fv(void)
{
    unsigned char value_1;
    struct Data_214200_C *object_1;
    struct Data_214200_C_58 *object_2;

    object_1 = D_L18_214200->field_c;
    object_2 = object_1->field_58;
    if (((unsigned int) D_L18_214204 >= 6U) || (object_2->field_c != 2) || (value_1 = object_1->field_45, (value_1 != 3))) {
        return 0;
    }
    object_2->field_c = (int) value_1;
    object_1->field_45 = 4U;
    return 1;
}
