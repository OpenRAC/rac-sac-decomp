/* GLOBALVARS_GetQuickSelectData__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the quick select slots of the active hero's profile.
 */

typedef struct PlayerInfo {
    char pad_00[0x44];
    int slot;                               /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerInfo *info;                       /* 0x574 */
    char pad_578[0x1FC];
    int level;                              /* 0x774 */
} PLAYER;

typedef struct HeroProfile {
    int unk_00[3];                          /* 0x00 */
    unsigned int quickSelect[8];            /* 0x0C */
    int experience;                         /* 0x2C */
    char unk_30[4];                         /* 0x30 */
} HeroProfile;

typedef struct GlobalVars {
    char pad_00[0x198D0];
    HeroProfile profiles[2];                /* 0x198D0 */
} GlobalVars;

extern GlobalVars *pGV;
extern PLAYER *g_pActivePlayer;

unsigned int *GLOBALVARS_GetQuickSelectData__Fv(void)
{
    return pGV->profiles[g_pActivePlayer->info->slot].quickSelect;
}
