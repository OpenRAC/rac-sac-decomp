/* PAUSEMODE_Init__FUi -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the pause mode: remembers the previous mode, resets the cursor effects and
 * backs up the settings. In a level it also saves the camera and player state for the
 * menu, hides the game HUD and silences the sound.
 */

typedef struct PauseModeData {
    int mode;                               /* 0x00 */
    int previousMode;                       /* 0x04 */
    int w08;
    int w0C;
    unsigned int argument;                  /* 0x10 */
    int w14;
    unsigned char b18;
    unsigned char closing;                  /* 0x19 */
    char pad_01A[0x66];
    int gadget;                             /* 0x80 */
} PauseModeData;

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct GadgetState {
    char pad_000[0x44];
    int current;                            /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x30];
    float x;                                /* 0x30 */
    float y;
    float z;                                /* 0x38 */
    char pad_03C[0xF8 - 0x3C];
    VEC4 rotation;                          /* 0xF8 */
    char pad_108[0x344 - 0x108];
    int state;                              /* 0x344 */
    char pad_348[0x574 - 0x348];
    GadgetState *gadgets;                   /* 0x574 */
} PLAYER;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;
extern PauseModeData g_PauseModeData;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFxUpperLight[];
extern PLAYER *g_pActivePlayer;
extern int g_GameToPauseData;
extern float D_L07_0024C694;
typedef struct FloatVar { float value; } FloatVar;
extern FloatVar D_L07_0024C6A4;
extern FloatVar D_L07_0024C6A8;
extern VEC4 D_L07_0038FB40;
extern void HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void BACKG_TEXTSTREAMER_Init__Fv(void);
extern float CAMERA_GetThisFrameLastUpdatedFov__Fv(void);
extern float CAMERA_GetDefaultFov__Fv(void);
extern void HUD_ForceHideAllMainGameHuds__FUi(unsigned int reason);
extern void HUD_UpdateMainGameHud__Fv(void);
extern void SOUND_PauseAll__Fb(unsigned char pause);
extern void SNDSTREAM_Pause__Fb(unsigned char pause);
extern void func_L07_097E78(void);
extern void func_L07_098170(void);
extern void GLOBALVARS_RestoreGameToTempSettings__Fv(void);
extern void AnimeWoosh_BackupDrawMobys__Fv(void);
extern void AnimeWoosh_ClearDrawMobies__Fv(void);

static __inline__ void CopyVec4(VEC4 *to, const VEC4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

void PAUSEMODE_Init__FUi(unsigned int argument)
{
    g_PauseModeData.previousMode = g_PauseModeData.mode;
    g_PauseModeData.closing = 0;
    HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
    HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFxUpperLight);
    BACKG_TEXTSTREAMER_Init__Fv();
    g_PauseModeData.argument = argument;
    D_L07_0024C694 = CAMERA_GetThisFrameLastUpdatedFov__Fv();
    D_L07_0024C694 = D_L07_0024C694 == 0.0f ? CAMERA_GetDefaultFov__Fv() : D_L07_0024C694;
    D_L07_0024C6A4.value = g_pActivePlayer->x;
    D_L07_0024C6A8.value = g_pActivePlayer->z;
    CopyVec4(&D_L07_0038FB40, &g_pActivePlayer->rotation);
    g_GameToPauseData = g_pActivePlayer->state;
    HUD_ForceHideAllMainGameHuds__FUi(3);
    HUD_UpdateMainGameHud__Fv();
    SOUND_PauseAll__Fb(1);
    SNDSTREAM_Pause__Fb(1);
    func_L07_097E78();
    func_L07_098170();
    GLOBALVARS_RestoreGameToTempSettings__Fv();
    g_PauseModeData.gadget = 1;
    if (g_pActivePlayer != 0) {
        g_PauseModeData.gadget = g_pActivePlayer->gadgets->current;
    }
    AnimeWoosh_BackupDrawMobys__Fv();
    AnimeWoosh_ClearDrawMobies__Fv();
}
