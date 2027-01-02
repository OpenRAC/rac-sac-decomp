/* GadgetBotController_Update__FP4Mobyf -- 372 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the gadget-bot challenges: returns to the menu once the screen has faded out, starts
 * a pending challenge, or opens the challenge menu while none is active. During a challenge
 * the level groups of the other challenges stay switched off.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
} Moby;

typedef struct ControllerParams {
    char pad_00[8];
    char groups[5];                 /* 0x08 */
} ControllerParams;

extern unsigned char D_L04_00289C8C;
extern unsigned char D_L04_00289C98;
extern unsigned char D_L04_00289C99;
extern unsigned char D_L04_00289C9A;
extern int D_L04_00289C9C;
extern int G_levelId;
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha,
                                            unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void GadgetBotController_GoToMenu__Fv(void);
extern void SCRNCHALLMENU_SetMapItemAvail__Fv(void);
extern int PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(unsigned int screen);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(int mode, unsigned char a, int b);
extern int GLOBALVARS_HasLevelBeenBeaten__FUi(unsigned int level);
extern void GadgetBotController_ActivateChallenge__FUi(unsigned int challenge);
extern unsigned int GadgetBotController_GetActiveChallengeId__Fv(void);
extern void LEVEL_OverrideGroup__FUcb(unsigned char group, int flag);
extern void GadgetBotController_Reset__FbT0(unsigned char a, unsigned char b);

void GadgetBotController_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;

    if (self->mode == 1) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            D_L04_00289C8C = 1;
            GadgetBotController_GoToMenu__Fv();
        }
    }
    if (D_L04_00289C8C) {
        SCRNCHALLMENU_SetMapItemAvail__Fv();
        PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(15);
        PAUSEMODE_SetPauseMode__FUibT1(0x24, 0, 0);
    } else {
        SCRNCHALLMENU_SetMapItemAvail__Fv();
        PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(15);
        if (self->phase) {
            if (G_levelId != 4 && !GLOBALVARS_HasLevelBeenBeaten__FUi(G_levelId))
                GadgetBotController_ActivateChallenge__FUi(0);
            self->phase = 0;
        } else if (D_L04_00289C9C == 0) {
            PAUSEMODE_SetPauseMode__FUibT1(0x24, 0, 0);
        } else {
            unsigned int i;

            for (i = 0; i < 5; i++) {
                if (i != GadgetBotController_GetActiveChallengeId__Fv() && params->groups[i])
                    LEVEL_OverrideGroup__FUcb(params->groups[i], 0);
            }
            if (D_L04_00289C98)
                GadgetBotController_Reset__FbT0(D_L04_00289C99, D_L04_00289C9A);
        }
    }
}
