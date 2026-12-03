extern void OperaButterfly_KillAll__Fv(void);

struct Data_2141F0 {
    unsigned char reserved_0[0x45];
    signed char field_45;
};

extern struct Data_2141F0 *D_L18_2141F0;

void OperaButterflyVerse_End__Fv(void)
{
    D_L18_2141F0->field_45 = 3;
    OperaButterfly_KillAll__Fv();
}
