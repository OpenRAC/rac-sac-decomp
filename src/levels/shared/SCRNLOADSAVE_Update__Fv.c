/* SCRNLOADSAVE_Update__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the load/save screen for game mode 4 when one of the two closing
 * buttons is pressed.
 */

extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void SCRNLOADSAVE_Update__Fv(void)
{
    if (CONTROLLER_GetButtonsPressed__FUi(0x16C4) & 0x410) {
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    }
}
