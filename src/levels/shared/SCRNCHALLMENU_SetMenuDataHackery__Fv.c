/* SCRNCHALLMENU_SetMenuDataHackery__Fv -- 1060 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the item list of the challenge menu for the current player and level: chooses which
 * nodes are listed, places them in their slots and marks the ones that can be chosen.
 */

typedef struct tPAUSEMENU_NODE {
    char pad_00[0xCC];
    unsigned char mapAvail;         /* 0xCC */
    unsigned char mapItemAvail;     /* 0xCD */
    char pad_CE[0x1A];
} tPAUSEMENU_NODE;

typedef struct tPAUSEMENU {
    tPAUSEMENU_NODE **items;        /* 0x00 */
    unsigned int numItems;          /* 0x04 */
    char pad_08[0xA0];
} tPAUSEMENU;

typedef struct PlayerInfo {
    char pad_00[0x44];
    int character;                  /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_000[0x574];
    PlayerInfo *info;               /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern tPAUSEMENU D_L01_0025E2F8;
extern tPAUSEMENU_NODE *D_L01_0025E2D0[10];
extern tPAUSEMENU_NODE D_L01_0025E018;
extern tPAUSEMENU_NODE D_L01_0025DAA8;
extern tPAUSEMENU_NODE D_L01_0025DB90;
extern tPAUSEMENU_NODE D_L01_0025DC78;
extern tPAUSEMENU_NODE D_L01_0025DD60;
extern tPAUSEMENU_NODE D_L01_0025DE48;
extern tPAUSEMENU_NODE D_L01_0025DF30;
extern tPAUSEMENU_NODE D_L01_0025E100;
extern tPAUSEMENU_NODE D_L01_0025E1E8;

extern void SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(tPAUSEMENU_NODE *node, unsigned int slot);
extern void SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(tPAUSEMENU_NODE *node, unsigned int slot);

void SCRNCHALLMENU_SetMenuDataHackery__Fv(void)
{
    if (g_pActivePlayer->info->character == 0) {
        D_L01_0025E2F8.numItems = 8;
        D_L01_0025E2D0[0] = &D_L01_0025E018;
        D_L01_0025E2D0[1] = &D_L01_0025DAA8;
        D_L01_0025E2D0[2] = &D_L01_0025DC78;
        D_L01_0025E2D0[3] = &D_L01_0025DD60;
        D_L01_0025E2D0[4] = &D_L01_0025DE48;
        D_L01_0025E2D0[5] = &D_L01_0025DF30;
        D_L01_0025E2D0[6] = &D_L01_0025E100;
        D_L01_0025E2D0[7] = &D_L01_0025E1E8;
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025E018, 0);
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025DAA8, 1);
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025DC78, 2);
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025DD60, 3);
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025DE48, 4);
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025DF30, 5);
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025E100, 6);
        SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(&D_L01_0025E1E8, 7);
        D_L01_0025DAA8.mapAvail = 1;
        D_L01_0025DAA8.mapItemAvail = 1;
        D_L01_0025DB90.mapItemAvail = 1;
    } else if (G_levelId == 2 || G_levelId == 7 || G_levelId == 15) {
        D_L01_0025E2F8.numItems = 6;
        D_L01_0025E2D0[0] = &D_L01_0025DAA8;
        D_L01_0025E2D0[1] = &D_L01_0025DC78;
        D_L01_0025E2D0[2] = &D_L01_0025DD60;
        D_L01_0025E2D0[3] = &D_L01_0025DF30;
        D_L01_0025E2D0[4] = &D_L01_0025E100;
        D_L01_0025E2D0[5] = &D_L01_0025E1E8;
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DAA8, 1);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DC78, 2);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DD60, 3);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DF30, 4);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E100, 5);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E1E8, 6);
    } else if (g_pActivePlayer->info->character == 4) {
        unsigned int i;

        D_L01_0025E2F8.numItems = 7;
        D_L01_0025E2D0[0] = &D_L01_0025E018;
        D_L01_0025E2D0[1] = &D_L01_0025DC78;
        D_L01_0025E2D0[2] = &D_L01_0025DD60;
        D_L01_0025E2D0[3] = &D_L01_0025DE48;
        D_L01_0025E2D0[4] = &D_L01_0025DF30;
        D_L01_0025E2D0[5] = &D_L01_0025E100;
        D_L01_0025E2D0[6] = &D_L01_0025E1E8;
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E018, 0);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DC78, 1);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DD60, 2);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DE48, 3);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DF30, 4);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E100, 5);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E1E8, 6);
        for (i = 0; i < D_L01_0025E2F8.numItems; i++) {
            D_L01_0025E2D0[i]->mapAvail = 1;
            D_L01_0025E2D0[i]->mapItemAvail = 1;
        }
    } else {
        unsigned int i;

        D_L01_0025E2F8.numItems = 6;
        D_L01_0025E2D0[0] = &D_L01_0025E018;
        D_L01_0025E2D0[1] = &D_L01_0025DC78;
        D_L01_0025E2D0[2] = &D_L01_0025DD60;
        D_L01_0025E2D0[3] = &D_L01_0025DF30;
        D_L01_0025E2D0[4] = &D_L01_0025E100;
        D_L01_0025E2D0[5] = &D_L01_0025E1E8;
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E018, 1);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DC78, 2);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DD60, 3);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025DF30, 4);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E100, 5);
        SCRNCHALLMENU_SetNodeSlot__FR15tPAUSEMENU_NODEUi(&D_L01_0025E1E8, 6);
        for (i = 0; i < D_L01_0025E2F8.numItems; i++) {
            D_L01_0025E2D0[i]->mapAvail = 1;
            D_L01_0025E2D0[i]->mapItemAvail = 1;
        }
        D_L01_0025DAA8.mapAvail = 0;
        D_L01_0025DAA8.mapItemAvail = 0;
        D_L01_0025DB90.mapItemAvail = 0;
    }
}
