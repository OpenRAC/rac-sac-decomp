/* SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi -- 560 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the quick select ring: follows the input while it is open, hands the chosen
 * weapon to the player when the button is let go and returns to the game.
 * Whether the player owns the gadget is asked twice and the first answer is ignored;
 * the retail code makes both calls.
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

typedef struct ControllerData {
    unsigned int buttons;           /* 0x00 */
} ControllerData;

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_GameToPauseData;

extern void SCRNQUICKSEL_UpdateUserInput__FPC14ControllerDataUi(const ControllerData *pad,
                                                               unsigned int arg);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(struct tHUDCYCLEFX *cycle);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha,
                                           unsigned char layer, unsigned char frames, int force);
extern void FADEOVERLAY_Update__Fv(void);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int HUDHELP_PretendHelpWasShown__Fi(int help);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(PLAYER *player, unsigned int weapon);
extern void CHEAT_Reset__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

/* Stops the game on a state that must not happen. */
#define HALT() (*(int *)0 = 0)

/* Whether the slot holds a gadget the player owns; the four-way ring has none. */
static __inline__ unsigned char IsSlotUsable(int slot)
{
    if (D_L01_003A9228.mode != 4) {
        GADGET_PlayerHasGadget__FUi(D_L01_003A9228.gadgets[slot]);
        if (GADGET_PlayerHasGadget__FUi(D_L01_003A9228.gadgets[slot]))
            return 1;
    }
    return 0;
}

void SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi(const ControllerData *pad, unsigned int arg)
{
    if (!D_L01_002636C8)
        return;
    switch (D_L01_003A9228.phase) {
    case 0:
        SCRNQUICKSEL_UpdateUserInput__FPC14ControllerDataUi(pad, arg);
        D_L01_003A9228.phase = 1;
        break;
    case 1:
        SCRNQUICKSEL_UpdateUserInput__FPC14ControllerDataUi(pad, arg);
        HUDFXCYCLE_Update__FP11tHUDCYCLEFX(D_L01_003A9228.cycle);
        if (pad != 0 && (pad->buttons & 0x10)) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0x80000000, 0x20, 0x20, 2, 0);
            FADEOVERLAY_Update__Fv();
            break;
        }
        if (D_L01_003A9228.mode == 4) {
            if (D_L01_003A9228.slot >= 0)
                D_L01_003A9228.lastRing = D_L01_003A9228.slot * 0.5f;
            else
                D_L01_003A9228.lastRing = -1;
        }
        if (D_L01_003A9228.slot >= 0 && D_L01_003A9228.gadgets != 0
            && IsSlotUsable(D_L01_003A9228.slot)) {
            D_L01_003A9228.previousWeapon = g_GameToPauseData;
            g_GameToPauseData = D_L01_003A9228.gadgets[D_L01_003A9228.slot];
            HUDHELP_PretendHelpWasShown__Fi(-0xB9);
            WEAPON_SetNextWeapon__FP6PLAYERUi(g_pActivePlayer, g_GameToPauseData);
        }
        D_L01_003A9228.phase = 2;
        break;
    case 2:
        CHEAT_Reset__Fv();
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        D_L01_003A9228.phase = 3;
        break;
    case 3:
        if (D_L01_003A9228.timer != 0)
            D_L01_003A9228.timer--;
        if (D_L01_003A9228.refresh != 0)
            D_L01_003A9228.refresh--;
        else
            D_L01_003A9228.mode = -1;
        break;
    default:
        HALT();
        break;
    }
}
