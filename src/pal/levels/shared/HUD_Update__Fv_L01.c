/* HUD_Update__Fv -- 1560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the whole in-game HUD for one frame: the debug triggers that exercise
 * each widget, the widgets themselves, the pause button and the quick select
 * state machine. Returns 0 while the HUD is switched off.
 * The original formats a debug text that is never read, shows two test dialogs
 * in a row, and updates the sniper range widget twice per frame.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} PLAYER;

typedef struct HudData {
    unsigned char unk_00;
    unsigned char versionOk;                /* 0x01 */
    unsigned char loaded;                   /* 0x02 */
} HudData;

typedef struct ControllerData ControllerData;
typedef struct CallbackQueue CallbackQueue;

extern PLAYER *g_pActivePlayer;
extern int HUD_subStateQSel;
extern CallbackQueue HUD_CallbackQuePreRender;
extern HudData D_L01_00392D80;

extern unsigned char D_L01_0025C6A0; /* HUD enabled */
extern unsigned char D_L01_0025C868; /* debug screens enabled */
extern unsigned char D_L01_0025C874; /* reload requested */
extern int D_L01_0025C87C;           /* argument of the test callback */
extern int D_L01_0025C880;           /* quick select delay */
extern int D_L01_0025C884;           /* frames left for the version warning */
extern unsigned char D_L01_0025C888; /* test: health bar */
extern float D_L01_0025C88C;
extern unsigned char D_L01_0025C890; /* test: callback queue */
extern int D_L01_0025C894;           /* test: memory card icon */
extern int D_L01_0025C898;           /* test: kill counter */
extern int D_L01_0025C89C;           /* test: round counter */
extern int D_L01_0025C8A0;           /* test: one-liner string */
extern int D_L01_0025C8A4;           /* test: user data key */
extern int D_L01_0025C8A8;           /* test: help message */
extern int D_L01_0025C8AC;           /* test: gadget */
extern unsigned char D_L01_0025C8B0;
extern unsigned char D_L01_0025C8B1;
extern unsigned char D_L01_0025C8B2; /* test: dialog */
extern unsigned int D_L01_0025C8B4;
extern int D_L01_0025C8B8;           /* test: timed dialog string */
extern unsigned char D_L01_0025C8BC; /* test: prompt queue */
extern int D_L01_0025C8C0;
extern unsigned char D_L01_0025C8C4; /* quick select pressed while unavailable */

extern const char D_L01_0029F938[]; /* "WARNING: HUD data ver, HUD will be weird and/or crash." */
extern const char D_L01_0029F970[];
extern const char D_L01_0029F978[]; /* "mytest" */
extern const char D_L01_0029F980[]; /* "Hello world" */
extern const char D_L01_0029F990[];
extern const char D_L01_0029F998[]; /* "cancel" */
extern const char D_L01_0029F9A0[]; /* "[squaresymbol] ok" */
extern const char D_L01_0029F9B8[]; /* "[trisymbol] cancel" */

extern int sprintf(char *out, const char *format, ...);
extern char *GetStr__Fi(int id);
extern int GetUsrData__Fi(int key);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void HUD_DebugScreens_Update__Fv(void);
extern void PAUSEMODE_UpdateDebounce__Fv(void);
extern void HUD_LoadHud__Fv(void);
extern void HUD_Init__FP4VEC4(VEC4 *pos);
extern void HUD_ShowOneLiner__FPCcbi(const char *text, int b, int frames);
extern void HUDGENHEALTHBAR_SetKeyValue__FUif(unsigned int index, float value);
extern void HUDGENHEALTHBAR_Refresh__FUiiibUiUc(unsigned int index, int a, int b, int kind, unsigned int color, unsigned char flag);
extern void HUD_TestCB__FPv(void *arg);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(CallbackQueue *queue, void (*callback)(void *), void *arg);
extern int HUDMEMCARD_Refresh__FUc(unsigned char kind);
extern void HUDKILLCOUNTER_Refresh__FUiUiUiUc(unsigned int kills, unsigned int current, unsigned int total, unsigned char frames);
extern void HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(unsigned int round, unsigned int current, unsigned int total, unsigned char frames, const char *text);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int notify);
extern void HUDDIAG_Show__FUiPcN21(unsigned int flags, const char *text, const char *ok, const char *cancel);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern void HUDPROMQ_Que__F17eHUDPROMQ_MSGTYPEii(int type, int msg, int arg);
extern void HUD_UpdateMainGameHud__Fv(void);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void GAMEMAP_Update__FP4VEC4(VEC4 *pos);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern unsigned int CONTROLLER_GetButtonsPressedRightNow__FUi(unsigned int pad);
extern ControllerData *CONTROLLER_GetData__FUi(unsigned int pad);
extern void HUDPROMQ_Update__FUi(unsigned int buttons);
extern void HUDDIAG_Update__FUi(unsigned int buttons);
extern void HUDDIAG_FadeOverlayUpdate__Fv(void);
extern void HUD_PromptUpdate__FUi(unsigned int buttons);
extern void HUDHELP_Update__Fv(void);
extern void HUDKILLCOUNTER_Update__Fv(void);
extern void HUDROUNDCOUNTER_Update__Fv(void);
extern void HUDSNIPERRANGE_Update__Fv(void);
extern void HUDMOOTATOR_Update__Fv(void);
extern void HUDGENHEALTHBAR_UpdateAll__Fv(void);
extern void HUD3DHEALTHBAR_Update__Fv(void);
extern void HUDHOLOMONOCLEBATTERY_Update__Fv(void);
extern void HUDMEMCARD_Update__Fv(void);
extern void PAUSEMODE_UpdateRefreshCounters__Fv(void);
extern void SCRNMAINMENU_ResetCurrentSelectionToMap__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void PAUSEMODE_GoIntoRoutedPauseMode__Fb(int routed);
extern int QUICKSELECT_IsAvailable__Fv(void);
extern int HUD_PromptIsShowing__Fv(void);
extern int HUD_GetPromptType__Fv(void);
extern void SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi(const ControllerData *data, unsigned int held);
extern int SCRNQUICKSEL_SwapPrevWeapon__Fv(void);
extern void HUDBOSSBAR_Update__Fv(void);
extern void HUDTIMERBAR_Update__Fv(void);
extern void HUDATTACKCHARGEBAR_Update__Fv(void);
extern void HUDTIMER_Update__Fv(void);
extern void FADEOVERLAY_Update__Fv(void);

int HUD_Update__Fv(void)
{
    char text[128];
    unsigned int buttons;

    if (!D_L01_0025C6A0)
        return 0;

    HUD_SetColorTargetColor__FUi(0xFFFFFFFF);
    if (D_L01_0025C868)
        HUD_DebugScreens_Update__Fv();
    PAUSEMODE_UpdateDebounce__Fv();

    if (D_L01_0025C874) {
        D_L01_0025C874 = 0;
        HUD_LoadHud__Fv();
        HUD_Init__FP4VEC4(&g_pActivePlayer->pos);
    }

    if (!D_L01_00392D80.versionOk || !D_L01_00392D80.loaded) {
        if (D_L01_0025C884 != 0) {
            D_L01_0025C884--;
            if (!D_L01_00392D80.versionOk)
                HUD_ShowOneLiner__FPCcbi(D_L01_0029F938, 0, 75);
        }
    }

    if (D_L01_0025C888) {
        D_L01_0025C888 = 0;
        HUDGENHEALTHBAR_SetKeyValue__FUif(0, D_L01_0025C88C);
        HUDGENHEALTHBAR_Refresh__FUiiibUiUc(0, 100, 200, 1, 0xFFFFFFFF, 2);
    }
    if (D_L01_0025C890) {
        D_L01_0025C890 = 0;
        CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePreRender, HUD_TestCB__FPv, &D_L01_0025C87C);
    }
    if (D_L01_0025C894 != 0) {
        D_L01_0025C894 = 0;
        HUDMEMCARD_Refresh__FUc(2);
    }
    if (D_L01_0025C898 != 0) {
        D_L01_0025C898 = 0;
        HUDKILLCOUNTER_Refresh__FUiUiUiUc(358, 5, 7, 75);
    }
    if (D_L01_0025C89C != 0) {
        D_L01_0025C89C = 0;
        HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(358, 5, 7, 75, 0);
    }
    if (D_L01_0025C8A0 != 0) {
        sprintf(text, GetStr__Fi(358), D_L01_0029F970, D_L01_0029F978);
        HUD_ShowOneLiner__FPCcbi(GetStr__Fi(D_L01_0025C8A0), 0, 5000);
        D_L01_0025C8A0 = 0;
    }
    if (D_L01_0025C8A4 != 0)
        GetUsrData__Fi(D_L01_0025C8A4);
    if (D_L01_0025C8A8 != 0) {
        HUDHELP_ForgetHelpWasShown__Fi(D_L01_0025C8A8);
        HUDHELP_showHelp__FPCciUibT3(0, D_L01_0025C8A8, 0xFFFFFFFF, 1, 0);
        D_L01_0025C8A8 = 0;
        HUD_ShowOneLiner__FPCcbi(GetStr__Fi(358), 0, 75);
    }
    if (D_L01_0025C8B0) {
        D_L01_0025C8B0 = 0;
        GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(D_L01_0025C8AC, D_L01_0025C8B1 ? 1 : 0, 1);
    }
    if (D_L01_0025C8B2) {
        HUDDIAG_Show__FUiPcN21(D_L01_0025C8B4, D_L01_0029F980, D_L01_0029F990, D_L01_0029F998);
        HUDDIAG_Show__FUiPcN21(D_L01_0025C8B4, D_L01_0029F980, D_L01_0029F9A0, D_L01_0029F9B8);
    }
    if (D_L01_0025C8B8 != 0) {
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(D_L01_0025C8B8), 0, 0);
        HUDDIAG_ShowFor__FUi(25);
        D_L01_0025C8B8 = 0;
    }
    if (D_L01_0025C8BC) {
        D_L01_0025C8BC = 0;
        HUDPROMQ_Que__F17eHUDPROMQ_MSGTYPEii(D_L01_0025C8C0, 0x78B, 0x71F);
    }

    HUD_UpdateMainGameHud__Fv();
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(4) && g_pActivePlayer != 0)
        GAMEMAP_Update__FP4VEC4(&g_pActivePlayer->pos);

    buttons = CONTROLLER_GetButtonsPressed__FUi(0x1EEE);
    HUDPROMQ_Update__FUi(buttons);
    if (!UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        HUDDIAG_Update__FUi(buttons);
        HUDDIAG_FadeOverlayUpdate__Fv();
    }
    HUD_PromptUpdate__FUi(buttons);
    HUDHELP_Update__Fv();
    HUDKILLCOUNTER_Update__Fv();
    HUDROUNDCOUNTER_Update__Fv();
    HUDSNIPERRANGE_Update__Fv();
    HUDMOOTATOR_Update__Fv();
    HUDGENHEALTHBAR_UpdateAll__Fv();
    HUDSNIPERRANGE_Update__Fv();
    HUD3DHEALTHBAR_Update__Fv();
    HUDHOLOMONOCLEBATTERY_Update__Fv();
    HUDMEMCARD_Update__Fv();
    PAUSEMODE_UpdateRefreshCounters__Fv();

    if ((buttons & 0x400) && !UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        SCRNMAINMENU_ResetCurrentSelectionToMap__Fv();
        HUDSOUND_Play__F9eHUDSOUND(6);
        PAUSEMODE_GoIntoRoutedPauseMode__Fb(0);
    } else {
        const ControllerData *data = CONTROLLER_GetData__FUi(0x302);
        unsigned int pressed = CONTROLLER_GetButtonsPressed__FUi(2);
        unsigned int held = CONTROLLER_GetButtonsPressedRightNow__FUi(2);

        if (!(held & 0x10))
            D_L01_0025C8C4 = 0;
        if (!QUICKSELECT_IsAvailable__Fv() && (pressed & 0x10))
            D_L01_0025C8C4 = 1;

        switch (HUD_subStateQSel) {
        case 0:
            if (!UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6) && QUICKSELECT_IsAvailable__Fv()
                && (!HUD_PromptIsShowing__Fv() || HUD_GetPromptType__Fv() == 1)
                && ((pressed & 0x10) || D_L01_0025C8C4)) {
                HUD_subStateQSel = 10;
                D_L01_0025C880--;
            } else {
                SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi(data, held);
                D_L01_0025C880 = 5;
            }
            break;
        case 10:
            if (held & 0x10) {
                if (D_L01_0025C880 == 0 && !UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
                    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(6, 1);
                    HUD_subStateQSel = 20;
                } else {
                    SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi(data, held);
                    D_L01_0025C880--;
                }
            } else {
                SCRNQUICKSEL_SwapPrevWeapon__Fv();
                HUD_subStateQSel = 20;
            }
            break;
        case 20:
            D_L01_0025C880 = 5;
            HUD_subStateQSel = 0;
            break;
        }
    }

    HUDBOSSBAR_Update__Fv();
    HUDTIMERBAR_Update__Fv();
    HUDATTACKCHARGEBAR_Update__Fv();
    HUDTIMER_Update__Fv();
    FADEOVERLAY_Update__Fv();
    return 1;
}
