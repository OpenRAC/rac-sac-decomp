/* SCRNOLDSAV_Exit__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the step of the old-save screen on exit; behind it lie the small
 * callbacks of the same screen, one of which returns to game mode 4.
 */

extern int D_L01_00263694;

extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void SCRNOLDSAV_Exit__Fv(void)
{
    D_L01_00263694 = 0;
}

int func_L01_0A04C8(void)
{
    return 1;
}

void func_L01_0A04D0(void)
{
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
}

void func_L01_0A04F0(void)
{
}
