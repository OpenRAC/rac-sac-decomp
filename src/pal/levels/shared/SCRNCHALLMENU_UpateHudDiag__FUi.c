/* SCRNCHALLMENU_UpateHudDiag__FUi -- 248 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the challenge menu's confirmation dialog: yes resets or quits the
 * active challenge, no closes the dialog, otherwise it stays open.
 */

extern unsigned char D_L01_0025DAA4;
extern unsigned char D_L01_0025E2F0;
extern unsigned char D_L01_0025E2F1;

extern unsigned int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void GadgetBotController_RequestReset__FbT0(int a, int b);
extern void GadgetBotController_GoToMenu__Fv(void);
extern void VehicleChallengeController_Reset__Fv(void);
extern void VehicleChallengeController_Quit__Fv(void);
extern void Arena_ResetChallenge__Fv(void);
extern void Arena_QuitChallenge__Fv(void);

void SCRNCHALLMENU_UpateHudDiag__FUi(unsigned int buttons)
{
    switch (HUDDIAG_GetLastInput__Fv()) {
    case 2:
        HUDDIAG_Terminate__Fb(0);
        break;
    case 1:
        if (D_L01_0025DAA4) {
            if (D_L01_0025E2F0)
                GadgetBotController_RequestReset__FbT0(1, 1);
            else if (D_L01_0025E2F1)
                VehicleChallengeController_Reset__Fv();
            Arena_ResetChallenge__Fv();
        } else {
            if (D_L01_0025E2F0)
                GadgetBotController_GoToMenu__Fv();
            else if (D_L01_0025E2F1)
                VehicleChallengeController_Quit__Fv();
            Arena_QuitChallenge__Fv();
        }
        HUDDIAG_Terminate__Fb(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        break;
    case 0:
    default:
        HUDDIAG_ShowFor__FUi(1);
        break;
    }
}
