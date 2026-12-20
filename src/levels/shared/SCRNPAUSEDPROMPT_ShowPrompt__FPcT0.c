/* SCRNPAUSEDPROMPT_ShowPrompt__FPcT0 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the pause prompt with its two text lines, arms the prompt flags and
 * opens the pause screen, or sets pause mode directly when the game is not
 * in the mode that uses the prompt.
 *
 * Adapted from rac5-sm-decomp src/levels/22_skyboard_kalidon/LEVEL_22_0B8268.c.
 */
extern char *D_L01_002636AC;
extern int D_L01_002636B4;
extern char D_L01_002636B8;

extern void HUDDIAG_Show__FUiPcN21(unsigned int, char *, char *, char *);
extern void HUDDIAG_ShowFor__FUi(unsigned int);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int);
extern void PAUSEMODE_SetPauseMode__FUibT1(unsigned int, int, int);

void SCRNPAUSEDPROMPT_ShowPrompt__FPcT0(char *text, char *text2)
{
    D_L01_002636AC = text;
    HUDDIAG_Show__FUiPcN21(1, text, text2, 0);
    D_L01_002636B4 = 1;
    D_L01_002636B8 = 0;
    HUDDIAG_ShowFor__FUi(10);
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        int differs = PAUSEMODE_GetCurrentPauseScreen__Fv() != 0x22;
        if (differs) {
            PAUSEMODE_RequestScreen__FUi(0x22);
        }
    } else {
        PAUSEMODE_SetPauseMode__FUibT1(0x22, 0, 0);
    }
}
