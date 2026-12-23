/* SCRNPAUSEDPROMPT_ShowPrompt__FPcUi -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the pause prompt with one text for a number of frames and opens its pause
 * screen, or sets the pause mode directly when the game is not paused.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SCRNPAUSEDPROMPT_ShowPrompt__FPcT0.c.
 */

extern int D_L01_002636B4;
extern unsigned char D_L01_002636B8;

extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *accept, char *cancel);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void PAUSEMODE_SetPauseMode__FUibT1(unsigned int screen, int a1, int a2);

static __inline__ int IsOnPauseScreen(int screen)
{
    return PAUSEMODE_GetCurrentPauseScreen__Fv() == screen;
}

void SCRNPAUSEDPROMPT_ShowPrompt__FPcUi(char *text, unsigned int frames)
{
    HUDDIAG_Show__FUiPcN21(0, text, 0, 0);
    D_L01_002636B4 = 0;
    D_L01_002636B8 = 0;
    HUDDIAG_ShowFor__FUi(frames);
    PAUSEMODE_SetPauseMode__FUibT1(0x22, 0, 0);
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        if (!IsOnPauseScreen(0x22)) {
            PAUSEMODE_RequestScreen__FUi(0x22);
        }
    } else {
        PAUSEMODE_SetPauseMode__FUibT1(0x22, 0, 0);
    }
}
