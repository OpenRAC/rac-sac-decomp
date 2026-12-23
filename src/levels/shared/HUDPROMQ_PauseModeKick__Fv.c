/* HUDPROMQ_PauseModeKick__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the prompt pause screen unless it is already up, or sets pause mode
 * directly when the game is not in the mode that uses the screen.
 */

extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern void PAUSEMODE_PushAndRequestPauseScreen__F18ePAUSEMODE_SCREENS(int screen);
extern void PAUSEMODE_SetPauseMode__FUibT1(unsigned int screen, int param_2, int param_3);

void HUDPROMQ_PauseModeKick__Fv(void)
{
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        int differs = PAUSEMODE_GetCurrentPauseScreen__Fv() != 0x20;

        if (differs) {
            PAUSEMODE_PushAndRequestPauseScreen__F18ePAUSEMODE_SCREENS(0x20);
        }
    } else {
        PAUSEMODE_SetPauseMode__FUibT1(0x20, 0, 0);
    }
}
