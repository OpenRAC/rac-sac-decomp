/* SCRNINVENTORY_Update__Fv -- 1960 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the inventory screen. A new mode asked for on the last frame is entered first (leaving the quick
 * select mode saves its eight slots). In the two item modes the pad moves the cursor over the grid of six
 * by three gadgets, keeps the chosen weapon, leaves for the pause menu or the game, or changes the mode;
 * then the gadget under the cursor is looked up and its description and object are prepared when it
 * changed. In the quick select mode the pad moves the cursor and the current slot and puts the gadget in
 * the slot, taking it out of the other ones.
 *
 * The branch that opens the quick select mode has the same two statements for both item modes. The retail
 * code holds them once, but still reads the mode and loads the number it was compared with.
 *
 * As in the retail code, the game asks a second time whether the player has the gadget before its
 * description is prepared, and `shownItem` is stored again with the same value.
 */

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

typedef struct InventoryState {
    int mode;                       /* 0x00 */
    int nextMode;                   /* 0x04 */
    int column;                     /* 0x08 */
    int row;                        /* 0x0C */
    int chosenColumn;               /* 0x10 */
    int chosenRow;                  /* 0x14 */
    unsigned int item;              /* 0x18 */
    unsigned int shownItem;         /* 0x1C */
    char pad_20[0x5C];
    const unsigned int *gadgets;    /* 0x7C */
    unsigned int objectGroup;       /* 0x80 */
    unsigned int objectId;          /* 0x84 */
    void *object;                   /* 0x88 */
    unsigned char selectable;       /* 0x8C */
    char pad_8D[0x4B];
    int slot;                       /* 0xD8 */
    unsigned int quickSelect[8];    /* 0xDC */
    tHUDCYCLEFX *slotCycle;         /* 0xFC */
    tHUDCYCLEFX *itemCycle;         /* 0x100 */
} InventoryState;

typedef struct GadgetData {
    int field_00;
    unsigned int kind;              /* 0x04 */
} GadgetData;

typedef struct GADGETDEF_s {
    unsigned int objectGroup;       /* 0x00 */
    unsigned int objectId;          /* 0x04 */
    char pad_08[0x44];
    unsigned int menuObjectGroup;   /* 0x4C */
    unsigned int menuObjectId;      /* 0x50 */
} GADGETDEF_s;

typedef struct PlayerControl {
    char pad_00[0x44];
    int field_44;                   /* 0x44 */
} PlayerControl;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerControl *field_574;       /* 0x574 */
} PLAYER;

extern InventoryState D_L01_003AA0B8;
extern char D_L01_003A9CB8[];
extern PLAYER *g_pActivePlayer;
extern unsigned int g_GameToPauseData;
extern unsigned int G_levelId;
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern unsigned int *GLOBALVARS_GetQuickSelectData__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GADGET_PlayerHasButItIsHidden__FUi(unsigned int gadget);
extern void *GADGET_IsItem__FUi(unsigned int gadget);
extern int CHEAT_CanSelectWeapon__Fv(void);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(PLAYER *player, unsigned int weapon);
extern int Arena_IsChallengeLevel__FUi(unsigned int level);
extern void SCRNINVENTORY_ReleaseItemGeoInst__Fv(void);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern GADGETDEF_s *GADGET_GetDataDef__FUi(unsigned int gadget);
extern void SCRNINVENTORY_InitInfo__Fv(void);
extern int SCRNINVENTORY_InitMoby__FUiUi(unsigned int group, unsigned int id);
extern void SCRNINVENTORY_UpdateMoby__FUi(unsigned int gadget);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *cycle);

/* Stops the game on a state that must not happen. */
#define HALT() (*(int *)0 = 0)

/* Hands the kept weapon to the player and leaves the screen. */
static __inline__ void Leave(void)
{
    unsigned int weapon = D_L01_003AA0B8.gadgets[D_L01_003AA0B8.chosenRow * 6 + D_L01_003AA0B8.chosenColumn];

    if (weapon != 0 && weapon != g_GameToPauseData
        && (D_L01_003AA0B8.chosenRow >= 0 || D_L01_003AA0B8.chosenColumn >= 0)) {
        g_GameToPauseData = weapon;
        WEAPON_SetNextWeapon__FP6PLAYERUi(g_pActivePlayer, weapon);
    }
    if (Arena_IsChallengeLevel__FUi(G_levelId))
        PAUSEMODE_RequestScreen__FUi(0xF);
    else
        PAUSEMODE_RequestScreen__FUi(3);
}

void SCRNINVENTORY_Update__Fv(void)
{
    unsigned int pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

    if (D_L01_003AA0B8.nextMode != 0) {
        if (D_L01_003AA0B8.mode == 3) {
            unsigned int *data = GLOBALVARS_GetQuickSelectData__Fv();
            unsigned int i;

            for (i = 0; i < 8; i++)
                data[i] = D_L01_003AA0B8.quickSelect[i];
        }
        D_L01_003AA0B8.mode = D_L01_003AA0B8.nextMode;
        D_L01_003AA0B8.nextMode = 0;
    }

    switch (D_L01_003AA0B8.mode) {
    case 1:
    case 2:
        if (g_pActivePlayer->field_574->field_44 == 0 && (pressed & 0x300)) {
            HUDSOUND_Play__F9eHUDSOUND(6);
            PAUSEMODE_RequestScreen__FUi(0x25);
        } else if (pressed & 4) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.row--;
            if (D_L01_003AA0B8.row < 0)
                D_L01_003AA0B8.row = 2;
        } else if (pressed & 8) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.row++;
            if (D_L01_003AA0B8.row >= 3)
                D_L01_003AA0B8.row = 0;
        } else if (pressed & 1) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.column--;
            if (D_L01_003AA0B8.column < 0)
                D_L01_003AA0B8.column = 5;
        } else if (pressed & 2) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.column++;
            if (D_L01_003AA0B8.column >= 6)
                D_L01_003AA0B8.column = 0;
        } else if (pressed & 0x80) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            if (D_L01_003AA0B8.selectable && GADGET_PlayerHasGadget__FUi(D_L01_003AA0B8.item)
                && !GADGET_PlayerHasButItIsHidden__FUi(D_L01_003AA0B8.item)
                && !GADGET_IsItem__FUi(D_L01_003AA0B8.item) && CHEAT_CanSelectWeapon__Fv()) {
                D_L01_003AA0B8.chosenColumn = D_L01_003AA0B8.column;
                D_L01_003AA0B8.chosenRow = D_L01_003AA0B8.row;
                HUDSOUND_Play__F9eHUDSOUND(1);
            } else {
                HUDSOUND_Play__F9eHUDSOUND(12);
            }
        } else if (pressed & 0x400) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            Leave();
        } else if (pressed & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            if (D_L01_003AA0B8.mode == 1) {
                Leave();
            } else {
                D_L01_003AA0B8.nextMode = 1;
                HUDSOUND_Play__F9eHUDSOUND(1);
            }
        } else if (pressed & 0x20) {
            if (D_L01_003AA0B8.mode == 1) {
                if (GADGET_PlayerHasGadget__FUi(D_L01_003AA0B8.item)) {
                    HUDSOUND_Play__F9eHUDSOUND(1);
                    D_L01_003AA0B8.nextMode = 2;
                    SCRNINVENTORY_ReleaseItemGeoInst__Fv();
                } else {
                    HUDSOUND_Play__F9eHUDSOUND(12);
                }
            } else {
                HUDSOUND_Play__F9eHUDSOUND(1);
                D_L01_003AA0B8.nextMode = 1;
            }
        } else if (pressed & 0x40) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            if (D_L01_003AA0B8.mode == 1) {
                HUDSOUND_Play__F9eHUDSOUND(1);
                D_L01_003AA0B8.nextMode = 3;
            } else {
                HUDSOUND_Play__F9eHUDSOUND(1);
                D_L01_003AA0B8.nextMode = 3;
            }
        }

        D_L01_003AA0B8.item = D_L01_003AA0B8.gadgets[D_L01_003AA0B8.row * 6 + D_L01_003AA0B8.column];
        if (GADGET_PlayerHasGadget__FUi(D_L01_003AA0B8.item) && D_L01_003AA0B8.item != D_L01_003AA0B8.shownItem) {
            GadgetData *data = GADGET_GetData__FUi(D_L01_003AA0B8.item);

            D_L01_003AA0B8.shownItem = D_L01_003AA0B8.item;
            if (data->kind == 1 || data->kind == 2)
                D_L01_003AA0B8.selectable = 1;
            else
                D_L01_003AA0B8.selectable = 0;
            if (D_L01_003AA0B8.item != 0 && GADGET_PlayerHasGadget__FUi(D_L01_003AA0B8.item)) {
                GADGETDEF_s *def;

                SCRNINVENTORY_InitInfo__Fv();
                D_L01_003AA0B8.shownItem = D_L01_003AA0B8.item;
                def = GADGET_GetDataDef__FUi(D_L01_003AA0B8.item);
                if (def != 0) {
                    if (def->menuObjectGroup != 0) {
                        D_L01_003AA0B8.objectGroup = def->menuObjectGroup;
                        D_L01_003AA0B8.objectId = def->menuObjectId;
                    } else {
                        D_L01_003AA0B8.objectGroup = def->objectGroup;
                        D_L01_003AA0B8.objectId = def->objectId;
                    }
                    if (SCRNINVENTORY_InitMoby__FUiUi(D_L01_003AA0B8.objectGroup, D_L01_003AA0B8.objectId) == 1)
                        SCRNINVENTORY_UpdateMoby__FUi(D_L01_003AA0B8.item);
                    else
                        D_L01_003AA0B8.object = 0;
                }
            } else {
                D_L01_003AA0B8.object = 0;
                D_L01_003A9CB8[0] = 0;
            }
        } else if (!GADGET_PlayerHasGadget__FUi(D_L01_003AA0B8.item)) {
             D_L01_003A9CB8[0] = 0;
            D_L01_003AA0B8.object = 0;
            D_L01_003AA0B8.item = 0;
            D_L01_003AA0B8.shownItem = 0;
        }
        break;
    case 3:
        if (pressed & 4) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.row--;
            if (D_L01_003AA0B8.row < 0)
                D_L01_003AA0B8.row = 2;
        } else if (pressed & 8) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.row++;
            if (D_L01_003AA0B8.row >= 3)
                D_L01_003AA0B8.row = 0;
        } else if (pressed & 1) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.column--;
            if (D_L01_003AA0B8.column < 0)
                D_L01_003AA0B8.column = 5;
        } else if (pressed & 2) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.column++;
            if (D_L01_003AA0B8.column >= 6)
                D_L01_003AA0B8.column = 0;
        } else if (pressed & 0x80) {
            unsigned int gadget = D_L01_003AA0B8.gadgets[D_L01_003AA0B8.row * 6 + D_L01_003AA0B8.column];

            if (GADGET_PlayerHasGadget__FUi(gadget) && !GADGET_PlayerHasButItIsHidden__FUi(gadget)
                && !GADGET_IsItem__FUi(gadget) && CHEAT_CanSelectWeapon__Fv()) {
                unsigned int i;

                HUDSOUND_Play__F9eHUDSOUND(1);
                D_L01_003AA0B8.quickSelect[D_L01_003AA0B8.slot] = gadget;
                for (i = 0; i < 8; i++) {
                    if (i != D_L01_003AA0B8.slot && D_L01_003AA0B8.quickSelect[i] == gadget)
                        D_L01_003AA0B8.quickSelect[i] = 0;
                }
                D_L01_003AA0B8.slot--;
                if (D_L01_003AA0B8.slot < 0)
                    D_L01_003AA0B8.slot = 7;
            } else {
                HUDSOUND_Play__F9eHUDSOUND(12);
            }
        } else if (pressed & 0x200) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.slot++;
            if (D_L01_003AA0B8.slot >= 8)
                D_L01_003AA0B8.slot = 0;
        } else if (pressed & 0x100) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.slot--;
            if (D_L01_003AA0B8.slot < 0)
                D_L01_003AA0B8.slot = 7;
        } else if (pressed & 0x20) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.nextMode = 2;
        } else if (pressed & 0x50) {
            HUDSOUND_Play__F9eHUDSOUND(8);
            D_L01_003AA0B8.nextMode = 1;
        }
        break;
    default:
        HALT();
        break;
    }

    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(D_L01_003AA0B8.itemCycle);
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(D_L01_003AA0B8.slotCycle);
    SCRNINVENTORY_UpdateMoby__FUi(0);
}
