/* HEROSKIN_LoadSelectedSpecilaSkin__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the special skin saved in the active player's profile slot, if one was
 * selected.
 */

typedef struct PlayerInfo {
    char pad_00[0x44];
    int slot;                               /* 0x44 */
} PlayerInfo;

typedef struct Player {
    char pad_00[0x574];
    PlayerInfo *info;                       /* 0x574 */
} Player;

typedef struct SlotSettings {
    int f00;                                /* 0x00 */
    signed char skin;                       /* 0x04 */
    char pad_05[0x2F];
} SlotSettings;

typedef struct GlobalVars {
    char pad_00[0x198FC];
    SlotSettings slots[4];                  /* 0x198FC */
} GlobalVars;

extern Player *g_pActivePlayer;
extern GlobalVars *pGV;
extern int D_L01_00254140;
extern void HEROSKIN_SwapGeomDef__Fv(void);

void HEROSKIN_LoadSelectedSpecilaSkin__Fv(void)
{
    int skin = pGV->slots[g_pActivePlayer->info->slot].skin;

    if (skin != 0) {
        D_L01_00254140 = skin;
        HEROSKIN_SwapGeomDef__Fv();
    }
}
