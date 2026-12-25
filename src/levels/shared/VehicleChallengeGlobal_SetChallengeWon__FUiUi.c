/* VehicleChallengeGlobal_SetChallengeWon__FUiUi -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records a won vehicle challenge: opens the next level after the first win of the
 * first section, pays the reward, counts the win and unlocks the next section.
 * The answer of GLOBALVARS_SetCanGoToLevel is not used, as in the retail code.
 */

typedef struct SectionEntry {
    int pad_00;
    int flags;                              /* 0x04 */
    char pad_08[0x10];
} SectionEntry;                             /* size 0x18 */

typedef struct GlobalVars {
    char pad_00[0xEC8];
    int bolts;                              /* 0xEC8 */
} GlobalVars;

extern GlobalVars *pGV;
extern SectionEntry D_L01_002B4F40[];
extern int func_L01_163900(unsigned int level);
extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern unsigned int VehicleChallengeGlobal_GetRewardBolts__FUiUi(unsigned int section, unsigned int level);
extern void VehicleChallengeGlobal_SetSectionLocked__FbUiUi(int locked, unsigned int section, unsigned int level);
extern unsigned char GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int index, unsigned char value, unsigned char mask);

void VehicleChallengeGlobal_SetChallengeWon__FUiUi(unsigned int section, unsigned int level)
{
    unsigned int flag;

    if (section == 0 && VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(section, level) == 0) {
        GLOBALVARS_SetCanGoToLevel__FUib(level + 1, 1);
        LEVEL_OnSuccessfulCompletion__Fv();
    }
    pGV->bolts += VehicleChallengeGlobal_GetRewardBolts__FUiUi(section, level);
    flag = D_L01_002B4F40[func_L01_163900(level)].flags + section;
    GLOBAL_SetFlag__FUiUcUc(flag, GLOBAL_GetFlag__FUiUc(flag, 0xFF) + 1, 0xFF);
    section++;
    if (section < 4)
        VehicleChallengeGlobal_SetSectionLocked__FbUiUi(0, section, level);
}
