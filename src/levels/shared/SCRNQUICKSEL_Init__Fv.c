/* SCRNQUICKSEL_Init__Fv -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the quick select ring: takes over the controls, hides the game displays,
 * resets the selection and picks the layout for the current gadget set.
 */

/* State of the quick select ring. */
typedef struct QuickSelectStruc {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    unsigned int previousWeapon;    /* 0x08 */
    int phase;                      /* 0x0C */
    int slot;                       /* 0x10 */
    void *layout;                   /* 0x14 */
    unsigned int *gadgets;          /* 0x18 */
    int field_1C;                   /* 0x1C */
    int lastButtons;                /* 0x20 */
    struct tHUDCYCLEFX *cycle;      /* 0x24 */
    int refresh;                    /* 0x28 */
    int mode;                       /* 0x2C */
    int timer;                      /* 0x30 */
    int lastRing;                   /* 0x34 */
} QuickSelectStruc;

extern QuickSelectStruc D_L01_003A9228;
extern unsigned char D_L01_002636C8; /* quick select enabled */
extern int D_L01_002636D0[];
extern int D_L01_002636F0[];

typedef struct GadgetState {
    char pad_00[0x44];
    int set;                        /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x574];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern void PAUSEMODE_ChangeControlContextHackery__FUi(unsigned int mode);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void HUD_ForceHideAllMainGameHuds__FUi(unsigned int reason);
extern unsigned int *GLOBALVARS_GetQuickSelectData__Fv(void);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern void CHEAT_Reset__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

/* Stops the game on a state that must not happen. */
#define HALT() (*(int *)0 = 0)

void SCRNQUICKSEL_Init__Fv(void)
{
    if (D_L01_002636C8) {
        PAUSEMODE_ChangeControlContextHackery__FUi(1);
        CONTROLLER_SetActiveContext__FUi(0x100);
        D_L01_003A9228.field_00 = 0;
        D_L01_003A9228.field_04 = 0;
        D_L01_003A9228.previousWeapon = 0;
        D_L01_003A9228.timer = 0;
        D_L01_003A9228.lastRing = -1;
        D_L01_003A9228.field_1C = -1;
        D_L01_003A9228.slot = -1;
        D_L01_003A9228.layout = 0;
        D_L01_003A9228.lastButtons = 0;
        HUD_ForceHideAllMainGameHuds__FUi(3);
        if (D_L01_003A9228.refresh != 0) {
            if (D_L01_003A9228.mode == 4) {
                D_L01_003A9228.gadgets = 0;
                D_L01_003A9228.layout = D_L01_002636F0;
            } else {
                HALT();
            }
        } else {
            D_L01_003A9228.gadgets = GLOBALVARS_GetQuickSelectData__Fv();
            switch (g_pActivePlayer->gadgets->set) {
            case 1:
                HUD_SetWidgetVisibility__FUib(0x26, 1);
                D_L01_003A9228.layout = D_L01_002636D0;
                break;
            case 0:
                HUD_SetWidgetVisibility__FUib(0x27, 1);
                D_L01_003A9228.layout = D_L01_002636F0;
                break;
            default:
                HALT();
                break;
            }
        }
        CHEAT_Reset__Fv();
        D_L01_003A9228.phase = 0;
        HUDSOUND_Play__F9eHUDSOUND(6);
    }
}
