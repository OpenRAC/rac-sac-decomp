/* MISSION_CollectChallengeLabels__FPUiib -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the text numbers of the challenges of a level, and returns how many there are.
 * With onlyNew the challenges that were already played get no text.
 */

extern int D_L01_0024D660[];
extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);
extern unsigned int Arena_GetRemapedLevelID__FUi(unsigned int level);
extern unsigned int GadgetBotGlobal_GetNumChallenges__FUi(unsigned int level);
extern unsigned int GadgetBotGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern unsigned int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern unsigned int GadgetBotChallengeLabelStart__Fi(int level);
extern unsigned int VehicleChallengeLabelStart__Fi(int level);

unsigned int MISSION_CollectChallengeLabels__FPUiib(unsigned int *labels, int level, int onlyNew)
{
    unsigned int count = 0;

    switch (level) {
    case 3:
    case 9:
    case 14:
    case 21:
    case 25: {
        int i;

        for (i = 0; i < 5; i++) {
            if (onlyNew && Arena_GetWinCount__FUiUi(level, i)) {
                labels[i] = 0;
            } else {
                labels[i] = D_L01_0024D660[Arena_GetRemapedLevelID__FUi(level)] + i;
                count++;
            }
        }
        return count;
    }
    case 4:
    case 20:
    case 28: {
        unsigned int i;

        for (i = 0; i < GadgetBotGlobal_GetNumChallenges__FUi(level); i++) {
            if (onlyNew && GadgetBotGlobal_GetSectionPlayedCount__FUiUi(i, level)) {
                labels[i] = 0;
            } else {
                labels[i] = GadgetBotChallengeLabelStart__Fi(level) + i;
                count++;
            }
        }
        return count;
    }
    case 8:
    case 17:
    case 26: {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            if (onlyNew && VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(i, level)) {
                labels[i] = 0;
            } else {
                labels[i] = VehicleChallengeLabelStart__Fi(level) + i;
                count++;
            }
        }
        return count;
    }
    default:
        return 0;
    }
}
