/* PAUSEMODE_Update__Fv -- 956 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one frame of the pause mode: reads the pads, updates the HUD helpers,
 * then the current pause screen, and last the fade behind the menu.
 * The European release adds screen 23, the choice of the language.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct ControllerData ControllerData;
typedef struct tHUDCYCLEFX tHUDCYCLEFX;

typedef struct PauseModeData {
    int mode;                               /* 0x00 */
    int previousMode;                       /* 0x04 */
    int w08;
    int screen;                             /* 0x0C */
} PauseModeData;

extern PauseModeData g_PauseModeData;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFxUpperLight[];
extern int D_L07_0024C69C;      /* frames left before the fade is refreshed */
extern int D_L07_0024C6A0;      /* screen that holds the fade back */
extern float D_L07_0024C698;    /* field of view of the camera */

extern void CONTROLLER_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern const ControllerData *CONTROLLER_GetData__FUi(unsigned int pad);
extern void HUDDIAG_Update__FUi(unsigned int value);
extern void HUDDIAG_FadeOverlayUpdate__Fv(void);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUDPROMQ_Update__FUi(unsigned int buttons);
extern void HUDMEMCARD_Update__Fv(void);
extern void BACKG_TEXTSTREAMER_Update__Fv(void);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern void FADEOVERLAY_Update__Fv(void);
extern void FADEOVERLAY_Pause_Update__Fv(void);
extern void func_FE_0379C8(void);
extern void CHEAT_Update__Fv(void);
extern float CAMERA_GetFov__Fv(void);
extern void AnimeWoosh_DrawBG__Fv(void);

extern void SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi(const ControllerData *pad, unsigned int buttons);
extern void SCRNMAINMENU_Update__Fv(void);
extern void SCRNOLDSAV_Update__Fv(void);
extern void SCRNMAP_Update__Fv(void);
extern void SCRNINVENTORY_Update__Fv(void);
extern void SCRNOPTIONS_Update__Fv(void);
extern void SCRNAUDIOVIS_Update__Fv(void);
extern void SCRNCAMCTR_Update__Fv(void);
extern void SCRNVENDOR_Update__Fv(void);
extern void SCRNHELPCONTROLS_Update__Fv(void);
extern void SCRNHELPMENU_Update__Fv(void);
extern void SCRNHELPLOG_Update__Fv(void);
extern void SCRNPROMPTQ_Update__Fv(void);
extern void SCRNLOADING_Update__Fv(void);
extern void SCRN_NOSCREEN_Update__Fv(void);
extern void SCRNPAUSEDPROMPT_Update__Fv(void);
extern void SCRNMP_IGSAVE_Update__Fv(void);
extern void SCRNHELPMOVES_Update__Fv(void);
extern void SCRNSPECIALMENU_Update__Fv(void);
extern void SCRNGAMECHEATS_Update__Fv(void);
extern void SCRNSKINSCREEN_Update__Fv(void);
extern void SCRNSKILLPOINTS_Update__Fv(void);
extern void SCRNCINEMATICS_Update__Fv(void);
extern void SCRNMODVENDOR_Update__Fv(void);
extern void SCRNMISSIONS_Update__Fv(void);
extern void SCRNCHEATS_Update__Fv(void);
extern void SCRN_CHOOSELANG_Update__Fv(void);
extern void SCRNGALACTICMAP_Update__Fv(void);
extern void SCRNCHALLMENU_Update__Fv(void);
extern void SCRNMAINMENUSIMPLE_Update__Fv(void);
extern void SCRNRATCHETARENA_Update__Fv(void);
extern void SCRNGADGETBOTARENA_Update__Fv(void);
extern void SCRNWRENCH_Update__Fv(void);
extern void SCRNVEHICLECHALLENGES_Update__Fv(void);

void PAUSEMODE_Update__Fv(void)
{
    unsigned int buttons;
    const ControllerData *pad;

    CONTROLLER_Update__Fv();
    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    HUDDIAG_Update__FUi(buttons);
    HUDDIAG_FadeOverlayUpdate__Fv();
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFxUpperLight);
    HUDPROMQ_Update__FUi(buttons);
    HUDMEMCARD_Update__Fv();
    BACKG_TEXTSTREAMER_Update__Fv();
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_SetColorTargetColor__FUi(0xFFFFFFFF);
    SOUND_Update__FPC7MATRIX4T0(0, 0);
    switch (g_PauseModeData.screen) {
    case 1:
        pad = CONTROLLER_GetData__FUi(0x302);
        SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi(pad, CONTROLLER_GetButtonsPressed__FUi(0x102));
        break;
    case 3:
        SCRNMAINMENU_Update__Fv();
        break;
    case 42:
        SCRNOLDSAV_Update__Fv();
        break;
    case 2:
        SCRNMAP_Update__Fv();
        break;
    case 4:
        SCRNINVENTORY_Update__Fv();
        break;
    case 5:
        SCRNOPTIONS_Update__Fv();
        break;
    case 6:
        SCRNAUDIOVIS_Update__Fv();
        break;
    case 7:
        SCRNCAMCTR_Update__Fv();
        break;
    case 8:
    case 16:
        SCRNVENDOR_Update__Fv();
        break;
    case 11:
        SCRNHELPCONTROLS_Update__Fv();
        break;
    case 24:
        SCRNHELPMENU_Update__Fv();
        break;
    case 25:
        SCRNHELPLOG_Update__Fv();
        break;
    case 32:
        SCRNPROMPTQ_Update__Fv();
        break;
    case 33:
        SCRNLOADING_Update__Fv();
        break;
    case 40:
        SCRN_NOSCREEN_Update__Fv();
        break;
    case 34:
        SCRNPAUSEDPROMPT_Update__Fv();
        break;
    case 41:
        SCRNMP_IGSAVE_Update__Fv();
        break;
    case 26:
        SCRNHELPMOVES_Update__Fv();
        break;
    case 27:
        SCRNSPECIALMENU_Update__Fv();
        break;
    case 28:
        SCRNGAMECHEATS_Update__Fv();
        break;
    case 29:
        SCRNSKINSCREEN_Update__Fv();
        break;
    case 30:
        SCRNSKILLPOINTS_Update__Fv();
        break;
    case 31:
        SCRNCINEMATICS_Update__Fv();
        break;
    case 12:
        SCRNMODVENDOR_Update__Fv();
        break;
    case 13:
        SCRNMISSIONS_Update__Fv();
        break;
    case 17:
        SCRNCHEATS_Update__Fv();
        break;
    case 23:
        SCRN_CHOOSELANG_Update__Fv();
        break;
    case 14:
        SCRNGALACTICMAP_Update__Fv();
        break;
    case 15:
        SCRNCHALLMENU_Update__Fv();
        break;
    case 39:
        SCRNMAINMENUSIMPLE_Update__Fv();
        break;
    case 35:
        SCRNRATCHETARENA_Update__Fv();
        break;
    case 36:
        SCRNGADGETBOTARENA_Update__Fv();
        break;
    case 37:
        SCRNWRENCH_Update__Fv();
        break;
    case 38:
        SCRNVEHICLECHALLENGES_Update__Fv();
        break;
    case 10:
    case 18:
        break;
    default:
        if (CONTROLLER_GetButtonsPressed__FUi(0x16C4) & 0x400) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
        break;
    }
    UPDATE_UpdateNoLcdDimming__Fv();
    if (D_L07_0024C69C != 0 && (g_PauseModeData.screen == 0 || g_PauseModeData.screen == D_L07_0024C6A0)) {
        D_L07_0024C69C--;
    }
    if (D_L07_0024C69C == 0) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xC0000000, 0x20, 0x20, 2, 0);
    }
    FADEOVERLAY_Update__Fv();
    FADEOVERLAY_Pause_Update__Fv();
    func_FE_0379C8();
    CHEAT_Update__Fv();
    D_L07_0024C698 = CAMERA_GetFov__Fv();
    AnimeWoosh_DrawBG__Fv();
}
