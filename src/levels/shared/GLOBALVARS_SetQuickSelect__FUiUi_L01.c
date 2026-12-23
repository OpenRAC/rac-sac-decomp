/* GLOBALVARS_SetQuickSelect__FUiUi -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a gadget in one of the eight quick select entries of the active player,
 * clearing any other entry that held it. Returns 1 when the entry changed.
 */

typedef struct PlayerInfo {
    char pad_00[0x44];
    int slot;                               /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerInfo *info;                       /* 0x574 */
} PLAYER;

typedef struct SlotSettings {
    unsigned int quickSelect[8];            /* 0x00 */
    char pad_20[0x14];
} SlotSettings;

typedef struct GlobalVars {
    char pad_00[0x198DC];
    SlotSettings slots[4];                  /* 0x198DC */
} GlobalVars;

/* The holders of the two live objects. */
typedef struct PlayerRef { PLAYER *instance; } PlayerRef;
typedef struct GlobalVarsRef { GlobalVars *instance; } GlobalVarsRef;

extern PlayerRef g_pActivePlayer;
extern GlobalVarsRef pGV;

int GLOBALVARS_SetQuickSelect__FUiUi(unsigned int entry, unsigned int gadget)
{
    unsigned int i;

    if (entry >= 8)
        return 0;
    if (pGV.instance->slots[g_pActivePlayer.instance->info->slot].quickSelect[entry] == gadget)
        return 0;
    for (i = 0; i < 8; i++) {
        if (pGV.instance->slots[g_pActivePlayer.instance->info->slot].quickSelect[i] == gadget)
            pGV.instance->slots[g_pActivePlayer.instance->info->slot].quickSelect[i] = 0;
    }
    pGV.instance->slots[g_pActivePlayer.instance->info->slot].quickSelect[entry] = gadget;
    return 1;
}
