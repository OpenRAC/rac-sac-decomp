/* SCRNOPTSTARTUP_Update__Fv -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the options screen of the front end: toggles the selected option,
 * changes the volumes while left or right is held, and applies the settings.
 * Two branches toggle the selected option with the same body, and the cursor colour is
 * set twice; the retail code holds the toggle twice and performs both stores.
 */

typedef struct MATRIX4 MATRIX4;
typedef struct AglRenderTargetBase AglRenderTargetBase;
typedef struct tHUDCYCLEFX tHUDCYCLEFX;

typedef struct GlobalVars {
    char pad_00[0xC];
    int option_0C;                  /* 0x0C */
    int option_10;                  /* 0x10 */
    char pad_14[4];
    int wideScreen;                 /* 0x18 */
    int volume_1C;                  /* 0x1C */
    int volume_20;                  /* 0x20 */
} GlobalVars;

typedef struct McpGlobals {
    char pad_00000[0x1C094];
    AglRenderTargetBase *renderTarget; /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *globals;            /* 0x00 */
} McpGlobalsRef;

typedef struct tPAUSEMENU {
    void **items;                   /* 0x00 */
    unsigned int numItems;          /* 0x04 */
    unsigned int selection;         /* 0x08 */
    char pad_0C[0x10];
    int cursorColor;                /* 0x1C */
    char pad_20[0x84];
} tPAUSEMENU;

extern GlobalVars *pGV;
extern McpGlobalsRef g_pMcpGlobals;
extern tPAUSEMENU D_FE_00107D10;
extern unsigned short D_FE_00107DB4;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];

extern void HUD_FontSetColor__FUi(unsigned int color);
extern void CONTROLLER_Update__Fv(void);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void FADEOVERLAY_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void SetAspectRatio__19AglRenderTargetBasef(AglRenderTargetBase *self, float ratio);
extern void SetAspectRatio__3Aglf(float ratio);
extern void GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv(void);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void func_FE_03EB10(void);
extern void GLOBALVARS_EnforceValidOnTempGameSettings__Fv(void);
extern void GLOBALVARS_UpdateGameFromTempSetings__Fv(void);
extern tHUDCYCLEFX *LEVELSTARTUP_GetCursorFX__Fv(void);

/* Gives the render target and the renderer the same aspect ratio. */
#define SET_ASPECT_RATIO(value)                                                                   \
    {                                                                                             \
        float ratio = (value);                                                                    \
                                                                                                  \
        SetAspectRatio__19AglRenderTargetBasef(g_pMcpGlobals.globals->renderTarget, ratio);       \
        SetAspectRatio__3Aglf(ratio);                                                             \
    }

/* Switches the selected option over and plays a sound, if it is one with two values. */
#define TOGGLE_OPTION()                                   \
    {                                                     \
        int changed = 1;                                  \
                                                          \
        switch (D_FE_00107D10.selection) {                \
        case 0:                                           \
            pGV->option_0C = 1 - pGV->option_0C;          \
            break;                                        \
        case 3:                                           \
            pGV->wideScreen = 1 - pGV->wideScreen;        \
            if (pGV->wideScreen) {                        \
                SET_ASPECT_RATIO(16.0f / 9.0f);           \
            } else {                                      \
                SET_ASPECT_RATIO(4.0f / 3.0f);            \
            }                                             \
            break;                                        \
        case 4:                                           \
            pGV->option_10 = 1 - pGV->option_10;          \
            break;                                        \
        default:                                          \
            changed = 0;                                  \
            break;                                        \
        }                                                 \
        if (changed) {                                    \
            HUDSOUND_Play__F9eHUDSOUND(11);               \
        }                                                 \
    }

void SCRNOPTSTARTUP_Update__Fv(void)
{
    unsigned int buttons;
    unsigned int held;

    HUD_FontSetColor__FUi(0xFFFFFFFF);
    CONTROLLER_Update__Fv();
    SOUND_Update__FPC7MATRIX4T0(0, 0);
    UPDATE_UpdateNoLcdDimming__Fv();
    FADEOVERLAY_Update__Fv();
    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
    held = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(1);
    if (buttons & 0x410) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(0x10, 12);
    } else if (buttons & 0x80) {
        TOGGLE_OPTION();
    } else if (buttons & 3) {
        TOGGLE_OPTION();
    } else if (held & 3) {
        int changed = 1;

        D_FE_00107DB4++;
        switch (D_FE_00107D10.selection) {
        case 1:
            pGV->volume_1C = (held & 1) ? pGV->volume_1C - 5 : pGV->volume_1C + 5;
            GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv();
            break;
        case 2:
            pGV->volume_20 = (held & 1) ? pGV->volume_20 - 5 : pGV->volume_20 + 5;
            GLOBALVARS_UpdateGameVolumeFromTempSettings__Fv();
            break;
        default:
            changed = 0;
            break;
        }
        if (changed && D_FE_00107DB4 >= 8) {
            HUDSOUND_Play__F9eHUDSOUND(11);
            D_FE_00107DB4 = 0;
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_FE_00107D10, buttons);
    }
    D_FE_00107D10.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
    func_FE_03EB10();
    GLOBALVARS_EnforceValidOnTempGameSettings__Fv();
    GLOBALVARS_UpdateGameFromTempSetings__Fv();
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(LEVELSTARTUP_GetCursorFX__Fv());
    D_FE_00107D10.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(LEVELSTARTUP_GetCursorFX__Fv());
}
