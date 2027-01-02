/* func_FE_007BD0 -- 120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame front-end step: updates the controller, and when the pause button
 * is pressed it refreshes the no-pause mode and moves between the game modes
 * 10 and 4. Otherwise it commits the camera to the display.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01ABE8.c.
 */

extern void CONTROLLER_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int port);
extern void PAUSEMODE_RefreshNoPauseMode__FUi(unsigned int mode);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void CAMERA_CommitToDisplay__Fv(void);

void func_FE_007BD0(void)
{
    CONTROLLER_Update__Fv();
    if (CONTROLLER_GetButtonsPressed__FUi(1) & 0x400) {
        PAUSEMODE_RefreshNoPauseMode__FUi(4);
        if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(10)) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            return;
        }
        if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(4))
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(10, 0);
    }
    CAMERA_CommitToDisplay__Fv();
}
