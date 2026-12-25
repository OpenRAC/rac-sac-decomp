/* GLOBALVARS_GetMinimumExperienceToHaveThisHitpoints__FP6PLAYERUi -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the experience of the first level that grants at least the given
 * hitpoints, the last level's when none does, or -1 without any level.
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

extern int GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(PLAYER *player);
extern HeroPowerLevelData *GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(PLAYER *player, unsigned int level);

int GLOBALVARS_GetMinimumExperienceToHaveThisHitpoints__FP6PLAYERUi(PLAYER *player, unsigned int hitpoints)
{
    int experience = -1;
    int level;

    for (level = 0; level < GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(player); level++) {
        HeroPowerLevelData *data = GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(player, level);

        if (data != 0) {
            experience = data->experience;
            if (data->hitpoints >= (int)hitpoints) {
                break;
            }
        }
    }
    return experience;
}
