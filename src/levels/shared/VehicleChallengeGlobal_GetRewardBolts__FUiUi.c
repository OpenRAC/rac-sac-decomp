/* VehicleChallengeGlobal_GetRewardBolts__FUiUi -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bolts the next run of a challenge section pays: full price the
 * first time, then a quarter, then a sixteenth.
 */

typedef struct {
    int field_00[3];
    unsigned int bolts[3]; /* 0x0C */
} ChallengeRewards;

extern ChallengeRewards D_L01_002B4F40[];

extern int func_L01_163900(int challenge);
extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int challenge);

unsigned int VehicleChallengeGlobal_GetRewardBolts__FUiUi(unsigned int section, unsigned int challenge)
{
    int index = func_L01_163900(challenge);

    if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(section, challenge) == 0) {
        return D_L01_002B4F40[index].bolts[section];
    }
    if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(section, challenge) == 1) {
        return D_L01_002B4F40[index].bolts[section] * 0.25f;
    }
    return D_L01_002B4F40[index].bolts[section] * 0.0625f;
}
