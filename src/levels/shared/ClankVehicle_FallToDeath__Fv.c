

struct Data_1F0910_58 {
    unsigned char reserved_0[0x74];
    int field_74;
};

struct Data_1F0910 {
    unsigned char reserved_0[0x58];
    struct Data_1F0910_58 *field_58;
};

extern struct Data_1F0910 *D_L08_1F0910;

void ClankVehicle_FallToDeath__Fv(void)
{
    struct Data_1F0910_58 *object_1;

    object_1 = D_L08_1F0910->field_58;
    object_1->field_74 = (int) (object_1->field_74 | 2);
}
