/* SCRNAUDIOVIS_Update__Fv -- 1020 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the audio and video options screen: leaves once the memory card is
 * idle, toggles the video options, moves the two volume sliders and applies
 * the changed settings to the game. The two buttons that toggle an option each
 * have their own copy of the same code.
 */

typedef struct tPAUSEMENU {
    void *items;                /* 0x00 */
    unsigned int numItems;      /* 0x04 */
    unsigned int selection;     /* 0x08 */
    char pad_0C[0x10];
    int cursorColor;            /* 0x1C */
} tPAUSEMENU;

typedef struct GlobalVars {
    char pad_00[0xC];
    int field_0C;               /* 0x0C */
    int field_10;               /* 0x10 */
    char pad_14[0x4];
    int widescreen;             /* 0x18 */
    int volumeA;                /* 0x1C */
    int volumeB;                /* 0x20 */
} GlobalVars;

typedef struct McpGlobals {
    char pad_00[0x1C094];
    struct AglRenderTargetBase *target; /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;
} McpGlobalsRef;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern int D_L01_0025CF18;
extern unsigned char D_L01_0025CF15;
extern unsigned short D_L01_0025D464;
extern tPAUSEMENU D_L01_0025D3C0;
extern GlobalVars *pGV;
extern McpGlobalsRef g_pMcpGlobals;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];

extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void SCRNAUDIOVIS_UpdateMemcardData__Fv(void);
extern void SetAspectRatio__19AglRenderTargetBasef(struct AglRenderTargetBase *self, float ratio);
extern void SetAspectRatio__3Aglf(float ratio);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void func_L01_098D00(void);
extern void GLOBALVARS_EnforceValidOnTempGameSettings__Fv(void);
extern void GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(float volume);
extern void GLOBALVARS_UpdateGameFromTempSetings__Fv(void);

/* Gives the render target and the renderer the same aspect ratio. */
#define SET_ASPECT_RATIO(value)                                                                 \
    {                                                                                           \
        float ratio = (value);                                                                  \
                                                                                                \
        SetAspectRatio__19AglRenderTargetBasef(g_pMcpGlobals.instance->target, ratio);          \
        SetAspectRatio__3Aglf(ratio);                                                           \
    }

/* Switches the selected option over and plays a sound, if it is one with two values. */
#define TOGGLE_OPTION()                                   \
    {                                                     \
        int toggled = 1;                                  \
                                                          \
        D_L01_0025CF15 = 1;                               \
        switch (D_L01_0025D3C0.selection) {               \
        case 0:                                           \
            pGV->field_0C = 1 - pGV->field_0C;            \
            break;                                        \
        case 3:                                           \
            pGV->widescreen = 1 - pGV->widescreen;        \
            if (pGV->widescreen) {                        \
                SET_ASPECT_RATIO(16.0f / 9.0f);           \
            } else {                                      \
                SET_ASPECT_RATIO(4.0f / 3.0f);            \
            }                                             \
            break;                                        \
        case 4:                                           \
            pGV->field_10 = 1 - pGV->field_10;            \
            break;                                        \
        default:                                          \
            toggled = 0;                                  \
            break;                                        \
        }                                                 \
        if (toggled) {                                    \
            HUDSOUND_Play__F9eHUDSOUND(0xB);              \
        }                                                 \
    }

void SCRNAUDIOVIS_Update__Fv(void)
{
    if (D_L01_0025CF18 == 2) {
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    } else if (D_L01_0025CF18 == 1) {
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            PAUSEMODE_RequestScreen__FUi(5);
        }
    } else {
        int volumeChanged = 0;
        unsigned int pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
        unsigned int held = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x16C4);
        int oldVolumeA = pGV->volumeA;
        int oldVolumeB = pGV->volumeB;

        if (pressed & 0x400) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_L01_0025CF18 = 2;
            SCRNAUDIOVIS_UpdateMemcardData__Fv();
        } else if (pressed & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_L01_0025CF18 = 1;
            SCRNAUDIOVIS_UpdateMemcardData__Fv();
        } else if (pressed & 0x80) {
            TOGGLE_OPTION();
        } else if (pressed & 3) {
            TOGGLE_OPTION();
        } else if (held & 3) {
            int moved;

            D_L01_0025D464++;
            D_L01_0025CF15 = 1;
            moved = 1;
            switch (D_L01_0025D3C0.selection) {
            case 1:
                pGV->volumeA = (held & 1) ? pGV->volumeA - 5 : pGV->volumeA + 5;
                break;
            case 2:
                pGV->volumeB = (held & 1) ? pGV->volumeB - 5 : pGV->volumeB + 5;
                break;
            default:
                moved = 0;
                break;
            }
            if (moved) {
                volumeChanged = D_L01_0025D464 >= 8;
            }
        } else {
            PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_0025D3C0, pressed);
        }

        D_L01_0025D3C0.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
        func_L01_098D00();
        GLOBALVARS_EnforceValidOnTempGameSettings__Fv();
        if (volumeChanged && (oldVolumeA != pGV->volumeA || oldVolumeB != pGV->volumeB)) {
            if (D_L01_0025D3C0.selection == 1) {
                if (pGV->volumeB != 0) {
                    float volume = pGV->volumeA;
                    float fullVolume = pGV->volumeB;

                    GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(volume / fullVolume);
                }
            } else {
                GLOBALVARS_UpdateGameFromTempSetings__Fv();
            }
            HUDSOUND_Play__F9eHUDSOUND(0xB);
            D_L01_0025D464 = 0;
        }
    }
}
