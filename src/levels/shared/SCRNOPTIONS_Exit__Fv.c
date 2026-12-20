/* SCRNOPTIONS_Exit__Fv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the options screen: clears the save-list flags, sets the hardcore
 * prompt flag and power-unlock state, and updates the pause-screen state.
 */

extern unsigned char G_listSaveFromGame;
extern unsigned char G_listSaveFromHardcorePrompt;
extern unsigned char D_L01_0026313C;
extern int D_L01_00263100;
extern int D_L01_00263104;
extern int D_L01_00263108;

extern void GLOBAL_SetFlag__FUiUcUc(unsigned int flag, unsigned char value, unsigned char mask);
extern void MCPI_PowerUnlock__Fv(void);
extern int PAUSEMODE_GetRequestedPauseScreen__Fv(void);

void SCRNOPTIONS_Exit__Fv(void)
{
    unsigned char hardcorePrompt;
    unsigned char powerUnlock;
    int pauseScreen;

    hardcorePrompt = G_listSaveFromHardcorePrompt;
    G_listSaveFromGame = 0;
    if (hardcorePrompt != 0) {
        GLOBAL_SetFlag__FUiUcUc(0xD0, 1, 0xFF);
    }
    powerUnlock = D_L01_0026313C;
    D_L01_00263100 = 0;
    D_L01_00263104 = 0;
    if (powerUnlock != 0) {
        MCPI_PowerUnlock__Fv();
        D_L01_0026313C = 0;
    }
    if (D_L01_00263108 != 1) {
        D_L01_00263108 = 0;
    } else {
        pauseScreen = PAUSEMODE_GetRequestedPauseScreen__Fv();
        if (pauseScreen == 0x20) {
            D_L01_00263108 = 2;
        } else {
            D_L01_00263108 = 0;
        }
    }
}
