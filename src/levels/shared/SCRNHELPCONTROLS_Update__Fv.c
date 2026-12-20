/* SCRNHELPCONTROLS_Update__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Polls the controller for the help-screen buttons: one press plays two
 * sounds and leaves to the main mode; another plays two sounds and goes
 * back to the previous pause screen, falling back to the main mode.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C36E8.c.
 */

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int index);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);

void SCRNHELPCONTROLS_Update__Fv(void)
{
    unsigned int v;

    v = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (v & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        return;
    }
    if (v & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        if (PAUSEMODE_RequestPreviousPauseScreen__Fv() == 0) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    }
}
