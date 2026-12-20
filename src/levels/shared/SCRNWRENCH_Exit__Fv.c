/* SCRNWRENCH_Exit__Fv -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On leaving the wrench screen, applies the selected wrench power when the
 * player owns its gadget visibly, or when it is the basic wrench.
 */

struct WrenchScreen {
    char pad_00[0x58];
    int power; /* 0x58 */
};

struct WrenchPowerEntry {
    char pad_00[0xC];
    unsigned int gadget; /* 0x0C */
};

extern struct WrenchScreen D_L01_003A9B80;
extern struct WrenchPowerEntry D_L01_002670B0[];

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GADGET_PlayerHasButItIsHidden__FUi(unsigned int gadget);
extern void Wrench_SetWrenchPower__F12WRENCHPOWERS(int power);

void SCRNWRENCH_Exit__Fv(void)
{
    unsigned int gadget = D_L01_002670B0[D_L01_003A9B80.power].gadget;

    if ((GADGET_PlayerHasGadget__FUi(gadget) && !GADGET_PlayerHasButItIsHidden__FUi(gadget)) || gadget == 1) {
        Wrench_SetWrenchPower__F12WRENCHPOWERS(D_L01_003A9B80.power);
    }
}
