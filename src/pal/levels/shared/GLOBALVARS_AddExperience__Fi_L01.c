/* GLOBALVARS_AddExperience__Fi -- 140 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Adds experience to the active hero's profile and shows the health bar.
 * Returns whether the hero was still below the highest level.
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

extern int GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(PLAYER *player);
extern void HUD_ShowHealth__Fi(int);

int GLOBALVARS_AddExperience__Fi(int amount)
{
    PLAYER *player = g_pActivePlayer;
    int added;

    if (player->level < GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(player)) {
        pGV->profiles[player->info->slot].experience += amount;
        HUD_ShowHealth__Fi(75);
        added = 1;
    } else {
        added = 0;
    }
    return added;
}
