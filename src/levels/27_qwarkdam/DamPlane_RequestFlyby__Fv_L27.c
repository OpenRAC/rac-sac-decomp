

struct Data_20BA3C {
    unsigned char reserved_0[0x58];
    int *field_58;
};

extern struct Data_20BA3C *D_L27_20BA3C;

void DamPlane_RequestFlyby__Fv(void)
{
    int *value_1;

    if (D_L27_20BA3C != 0) {
        value_1 = D_L27_20BA3C->field_58;
        *value_1 += 1;
    }
}
