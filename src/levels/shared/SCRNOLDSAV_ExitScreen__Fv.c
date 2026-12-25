/* SCRNOLDSAV_ExitScreen__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the old-save screen: back to the previous pause screen, or to the game
 * when there is none.
 */

extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void SCRNOLDSAV_ExitScreen__Fv(void)
{
    if (!PAUSEMODE_RequestPreviousPauseScreen__Fv()) {
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    }
}
