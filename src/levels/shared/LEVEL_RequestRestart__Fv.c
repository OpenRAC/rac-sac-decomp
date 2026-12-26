/* LEVEL_RequestRestart__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the game-mode layer for a restart (mode 8, case 8 of the
 * UPDATE_SetGameMode switch).
 */

extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, void *arg);

void LEVEL_RequestRestart__Fv(void)
{
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(8, (void *)0);
}
