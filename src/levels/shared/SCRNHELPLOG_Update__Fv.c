/* SCRNHELPLOG_Update__Fv -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the help-log screen: repeats the held direction buttons
 * and leaves the screen or passes the buttons to the menu.
 */

typedef struct {
    char pad_00[0xA4];
} tPAUSEMENU;

extern int D_L01_0026292C;
extern tPAUSEMENU D_L01_003A6890;

extern void *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void SCRNHELPLOG_Update__Fv(void)
{
    unsigned int buttons;

    PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A6890);
    buttons = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x16C4);
    if (buttons & 0xC) {
        if (D_L01_0026292C != 0) {
            buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
            D_L01_0026292C = D_L01_0026292C - 1;
        } else {
            D_L01_0026292C = 5;
        }
    } else {
        D_L01_0026292C = 5;
    }
    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        HUDSOUND_Play__F9eHUDSOUND(0);
        if (PAUSEMODE_RequestPreviousPauseScreen__Fv() == 0) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A6890, buttons);
    }
}
