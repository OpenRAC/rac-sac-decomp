/* SCRNSKILLPOINTS_Update__Fv -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the skill-points screen: reads the pressed buttons,
 * runs the repeat counter, plays the menu sounds and routes to the pause
 * menu or back to the game mode.
 */
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(void *menu, unsigned int buttons);
extern void *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(void *menu);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int a, unsigned int b);
extern int D_L01_00265464;
extern char D_L01_003A9750[];

void SCRNSKILLPOINTS_Update__Fv(void)
{
    unsigned int buttons;
    void *node;
    int *counter;

    buttons = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x16C4);
    if (buttons & 0xC) {
        counter = &D_L01_00265464;
        if (*counter != 0) {
            buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
            *counter = *counter - 1;
        } else {
            *counter = 4;
        }
    } else {
        D_L01_00265464 = 4;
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
        PAUSEMENU_Update__FP10tPAUSEMENUUi(D_L01_003A9750, buttons);
    }
    node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003A9750);
    if (node != 0) {
        unsigned int v = *(unsigned int *)((char *)node + 0xDC);
        if (v != 0) {
            BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, v);
        }
    }
}
