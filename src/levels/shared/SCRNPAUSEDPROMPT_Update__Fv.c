/* SCRNPAUSEDPROMPT_Update__Fv -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the paused-prompt mode is active, shows the diagnostic prompt; when
 * the last input confirms it, or the prompt is no longer showing, plays the
 * prompt sound, terminates the prompt, runs the pending callback, and sets
 * the game mode.
 */

extern int D_L01_002636B4;
extern char *D_L01_002636AC;
extern char *D_L01_002636B0;
extern void (*D_L01_002636BC)(int);
extern int D_L01_003A9220;

extern void HUDDIAG_Show__FUiPcN21(unsigned int mode, char *text, char *first_option, char *second_option);
extern int HUDDIAG_GetLastInput__Fv(void);
extern int HUDDIAG_IsShowing__Fv(void);
extern void HUDDIAG_Terminate__Fb(int keep);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

void SCRNPAUSEDPROMPT_Update__Fv(void)
{
    int status;

    status = 0;
    if (D_L01_002636B4 == 1) {
        HUDDIAG_Show__FUiPcN21(1, D_L01_002636AC, D_L01_002636B0, 0);
        status = HUDDIAG_GetLastInput__Fv();
    }
    if (status == 1 || HUDDIAG_IsShowing__Fv() == 0) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDDIAG_Terminate__Fb(0);
        if (D_L01_002636BC != 0) {
            D_L01_002636BC(D_L01_003A9220);
            D_L01_002636BC = 0;
            D_L01_003A9220 = 0;
        }
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    }
}
