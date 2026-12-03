extern void LEVEL_RequestRestart__Fv(void);

struct Data_25BFC0 {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

extern struct Data_25BFC0 *D_L07_25BFC0;

void Lvl03DanceController_Restart__Fv(void)
{
    if (D_L07_25BFC0 != 0) {
        if (D_L07_25BFC0->field_45 == 1) {
            LEVEL_RequestRestart__Fv();
        }
    }
}
