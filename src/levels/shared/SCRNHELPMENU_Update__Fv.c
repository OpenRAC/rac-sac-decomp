/* SCRNHELPMENU_Update__Fv -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the help menu: back and start buttons, confirming the selected
 * entry and moving the cursor, then refreshes the cursor colour.
 */

typedef struct MenuNode {
    int id;                                 /* 0x00 */
    char pad_04[0xC8];
    unsigned char enabled;                  /* 0xCC */
    char pad_CD[3];
    int screen;                             /* 0xD0 */
} MenuNode;

typedef struct tPAUSEMENU {
    MenuNode **nodes;                       /* 0x00 */
    int unk_04;                             /* 0x04 */
    int current;                            /* 0x08 */
    char pad_0C[0x10];
    unsigned int cursorColor;               /* 0x1C */
} tPAUSEMENU;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int flags);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx;
extern tPAUSEMENU D_L01_00262680;
extern int D_L01_00262728;                  /* screen to go back to */

void SCRNHELPMENU_Update__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        if (D_L01_00262728 != 0) {
            PAUSEMODE_RequestScreen__FUi(D_L01_00262728);
            D_L01_00262728 = 0;
        } else {
            PAUSEMODE_RequestScreen__FUi(3);
        }
    } else if (buttons & 0x80) {
        if (D_L01_00262680.nodes[D_L01_00262680.current]->enabled) {
            int screen;

            HUDSOUND_Play__F9eHUDSOUND(1);
            screen = D_L01_00262680.nodes[D_L01_00262680.current]->screen;
            if (screen == 0) {
                HUDSOUND_Play__F9eHUDSOUND(7);
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            } else {
                HUDSOUND_Play__F9eHUDSOUND(6);
                PAUSEMODE_RequestScreen__FUi(screen);
            }
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_00262680, buttons);
    }
    D_L01_00262680.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&PAUSEMODE_G_CursorCycleFx);
}
