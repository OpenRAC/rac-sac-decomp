/* SCRNLOADING_Update__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the loading screen: shows its diagnostic text and dispatches
 * movie requests; once the loading-done byte is set, plays the confirm
 * sound, terminates the diagnostic and switches the game mode.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C4580.c.
 */

extern unsigned char D_L01_00262934;
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int mode, char *text, char *a, char *b);
extern void VID_MovieRequestDispatch__Fv(void);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void SCRNLOADING_Update__Fv(void)
{
    char *text;

    text = GetStr__Fi(0x78D);
    HUDDIAG_Show__FUiPcN21(0, text, 0, 0);
    VID_MovieRequestDispatch__Fv();
    if (D_L01_00262934 != 0) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDDIAG_Terminate__Fb(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    }
}
