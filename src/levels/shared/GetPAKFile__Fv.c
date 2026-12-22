/* GetPAKFile__Fv -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the file of the texture package for the hero that is played and the current level.
 */

typedef struct HeroInfo {
    char pad0[0x44];
    unsigned int hero;
} HeroInfo;

typedef struct PLAYER {
    char pad0[0x574];
    HeroInfo *info;
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;

int GetPAKFile__Fv(void)
{
    switch (g_pActivePlayer->info->hero) {
    case 0:
        return 16;
    case 2:
        return 19;
    case 3:
        return G_levelId != 5 ? 20 : 21;
    case 4:
        if (G_levelId == 17 || G_levelId == 26)
            return 18;
        return G_levelId != 8 ? 22 : 23;
    case 1:
        return 17;
    default:
        return 0;
    }
}
