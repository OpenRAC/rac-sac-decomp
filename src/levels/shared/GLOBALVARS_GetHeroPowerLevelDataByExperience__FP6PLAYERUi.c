/* GLOBALVARS_GetHeroPowerLevelDataByExperience__FP6PLAYERUi -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the progression entry of the level reached with this experience.
 * Each hero has its own table.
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

typedef struct HeroPowerLevelData {
    int unk_00;                             /* 0x00 */
    int experience;                         /* 0x04 */
    int hitpoints;                          /* 0x08 */
} HeroPowerLevelData;

extern HeroPowerLevelData g_LevelProgressionExperienceData_Ratchet[];
extern HeroPowerLevelData D_L01_002537D0[];
extern int GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(PLAYER *player);

HeroPowerLevelData *GLOBALVARS_GetHeroPowerLevelDataByExperience__FP6PLAYERUi(PLAYER *player, unsigned int experience)
{
    int maxLevel = GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(player);
    HeroPowerLevelData *table;
    unsigned int last;
    unsigned int i;

    if (maxLevel == 0) {
        return 0;
    }
    last = maxLevel - 1;
    if (player->info->slot == 0) {
        table = g_LevelProgressionExperienceData_Ratchet;
    } else {
        table = D_L01_002537D0;
    }
    for (i = 0; i < last; i++) {
        if ((int)experience < table[i + 1].experience) {
            return &table[i];
        }
    }
    return &table[last];
}
