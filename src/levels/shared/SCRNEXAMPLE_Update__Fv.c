/* SCRNEXAMPLE_Update__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the pressed buttons and either leaves the example mode for the
 * menu or plays the feedback sound and opens the pause screen.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C36E8.c.
 */

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);

void SCRNEXAMPLE_Update__Fv(void)
{
    unsigned int buttons;

    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        return;
    }
    if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        if (PAUSEMODE_RequestPreviousPauseScreen__Fv() == 0) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    }
}
