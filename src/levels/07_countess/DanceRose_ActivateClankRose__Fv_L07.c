

struct Data_25B150 {
    unsigned char reserved_0[0x64];
    int field_64;
};

extern struct Data_25B150 *D_L07_25B150;

void DanceRose_ActivateClankRose__Fv(void)
{
    D_L07_25B150->field_64 = (int) (D_L07_25B150->field_64 & ~0x20);
}
