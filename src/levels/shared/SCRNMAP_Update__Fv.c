/* SCRNMAP_Update__Fv -- 836 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the map screen for one frame: scrolls and zooms the map with the controller, closes the screen or
 * opens another one on a button, and advances the pulsing colours.
 *
 * The level number is handed out by a small inline function through a pointer: the retail code keeps
 * it in two registers, one for the first three comparisons and one for the last two.
 */

typedef struct ControllerState {
    unsigned int buttons;           /* 0x00 */
} ControllerState;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

/* A truth value of one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct GadgetState {
    char pad_00[0x44];
    int set;                        /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x574];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern int D_L01_0026306C;
extern int D_L01_00263070;
extern tHUDCYCLEFX D_L01_00263080;
extern tHUDCYCLEFX D_L01_002630A8;
extern unsigned int D_L01_002630EC;
extern float D_L01_002630F0;
extern float g_ZoomFactor;
extern float g_ZoomSpeed;
extern float g_zoomInMax;
extern float g_zoomInMin;

extern unsigned int CHEAT_IsActive__FUi(unsigned int cheat);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int context);
extern unsigned char GAMEMAP_IsMapValid__Fv(void);
extern int GAMEMAP_IsMapLoaded__Fv(void);
extern ControllerState *CONTROLLER_GetData__FUi(unsigned int context);
extern ControllerState *CONTROLLER_GetState__FUi(unsigned int context);
extern int CONTROLLER_GetRawStickX__FPC15ControllerState(const ControllerState *state);
extern int CONTROLLER_GetRawStickY__FPC15ControllerState(const ControllerState *state);
extern void SCRNMAP_ClampMapOffset__FPiT0(int *x, int *y);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int Arena_IsChallengeLevel__FUi(unsigned int level);
extern int PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *cycle);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *cycle);
extern void GAMEMAP_SetColorIndexForHiddenMap__FUiUi(unsigned int index, unsigned int color);

static __inline__ int IsSet(int set)
{
    return g_pActivePlayer->gadgets->set == set;
}

static __inline__ void GetLevel(int *level)
{
    *level = G_levelId;
}

/* Plays a sound and tells whether the level leaves the map for the challenge screen. */
static __inline__ Bool UsesChallengeScreen(void)
{
    Bool result;

    result.value = 0;
    HUDSOUND_Play__F9eHUDSOUND(0);
    if (Arena_IsChallengeLevel__FUi(G_levelId)) {
        result.value = 1;
    } else {
        int level;

        GetLevel(&level);
        if ((level == 4 && !IsSet(1)) || level == 17 || (level == 20 && !IsSet(1))
            || G_levelId == 28 || G_levelId == 8) {
            result.value = 1;
        }
    }
    return result;
}

void SCRNMAP_Update__Fv(void)
{
    int cheat = CHEAT_IsActive__FUi(3);
    unsigned int pressed = CONTROLLER_GetButtonsPressed__FUi(0x16C4);

    if (GAMEMAP_IsMapValid__Fv()) {
        ControllerState *data = CONTROLLER_GetData__FUi(0x16C4);
        ControllerState *state = CONTROLLER_GetState__FUi(0x16C4);
        signed char x = (int)(CONTROLLER_GetRawStickX__FPC15ControllerState(state) * D_L01_002630F0);
        signed char y = (int)(CONTROLLER_GetRawStickY__FPC15ControllerState(state) * D_L01_002630F0);

        if (cheat) {
            D_L01_0026306C += x / 5;
        } else {
            D_L01_0026306C -= x / 5;
        }
        D_L01_00263070 -= y / 5;
        SCRNMAP_ClampMapOffset__FPiT0(&D_L01_0026306C, &D_L01_00263070);
        if (data != 0) {
            if (data->buttons & 0x20) {
                g_ZoomFactor += g_ZoomSpeed;
                if (g_ZoomFactor > g_zoomInMax) {
                    g_ZoomFactor = g_zoomInMax;
                }
            } else if (data->buttons & 0x40) {
                g_ZoomFactor -= g_ZoomSpeed;
                if (g_ZoomFactor < g_zoomInMin) {
                    g_ZoomFactor = g_zoomInMin;
                }
            }
        }
    }
    if ((pressed & 0x10) || !GAMEMAP_IsMapLoaded__Fv()) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        if (UsesChallengeScreen().value) {
            PAUSEMODE_RequestScreen__FUi(15);
        } else if (D_L01_002630EC != 0) {
            PAUSEMODE_RequestScreen__FUi(D_L01_002630EC);
            D_L01_002630EC = 0;
        } else {
            PAUSEMODE_RequestScreen__FUi(3);
        }
    } else if (pressed & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (pressed & 0x80) {
        HUDSOUND_Play__F9eHUDSOUND(6);
        PAUSEMODE_RequestScreen__FUi(13);
    }
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(&D_L01_00263080);
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(&D_L01_002630A8);
    GAMEMAP_SetColorIndexForHiddenMap__FUiUi(10, HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&D_L01_002630A8));
}
