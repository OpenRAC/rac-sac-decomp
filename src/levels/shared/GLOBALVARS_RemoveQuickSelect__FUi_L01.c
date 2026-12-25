/* GLOBALVARS_RemoveQuickSelect__FUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the quick select slot of the active character that holds the given
 * gadget. Returns whether the gadget was found.
 */

typedef struct CharacterInfo {
    char pad_00[0x44];
    int character;                  /* 0x44 */
} CharacterInfo;

typedef struct PLAYER {
    char pad_000[0x574];
    CharacterInfo *info;            /* 0x574 */
} PLAYER;

typedef struct CharacterData {
    unsigned int quickSelect[8];    /* 0x00 */
    int experience;                 /* 0x20 */
    char pad_24[0x10];
} CharacterData;

typedef struct GlobalVars {
    char pad_00[0x198DC];
    CharacterData characters[2];    /* 0x198DC */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *p;
} GlobalVarsRef;

typedef struct PlayerRef {
    PLAYER *p;
} PlayerRef;

extern GlobalVarsRef pGV;
extern PlayerRef g_pActivePlayer;

int GLOBALVARS_RemoveQuickSelect__FUi(unsigned int gadget)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (pGV.p->characters[g_pActivePlayer.p->info->character].quickSelect[i] == gadget) {
            pGV.p->characters[g_pActivePlayer.p->info->character].quickSelect[i] = 0;
            return 1;
        }
    }
    return 0;
}
