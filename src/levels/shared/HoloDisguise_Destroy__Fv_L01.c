extern void HoloDisguise_Destroy__FP4Moby(void);

struct Data_27DD80 {
    unsigned char reserved_0[0x11E0];
    int field_11e0;
};

extern struct Data_27DD80 *D_L01_27DD80;

void HoloDisguise_Destroy__Fv(void)
{
    if (D_L01_27DD80->field_11e0 != 0) {
        HoloDisguise_Destroy__FP4Moby();
    }
}
