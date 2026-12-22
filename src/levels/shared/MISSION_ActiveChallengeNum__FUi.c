/* MISSION_ActiveChallengeNum__FUi -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of the last challenge of a level that is unlocked, or -1 when all of
 * them are or the level has none.
 */

extern int Arena_IsChallengeUnlocked__FUiUi(unsigned int level, unsigned int challenge);
extern int GadgetBotGlobal_GetHighestAvailableChallenge__FUi(unsigned int level);
extern int VehicleChallengeGlobal_IsSectionLocked__FUiUi(unsigned int section, unsigned int level);

int MISSION_ActiveChallengeNum__FUi(unsigned int level)
{
    switch (level) {
    case 3:
    case 9:
    case 14:
    case 21:
    case 25: {
        int i;

        for (i = 0; i < 5; i++) {
            if (!Arena_IsChallengeUnlocked__FUiUi(level, i))
                return i - 1;
        }
        return -1;
    }
    case 4:
    case 20:
    case 28:
        return GadgetBotGlobal_GetHighestAvailableChallenge__FUi(level);
    case 8:
    case 17:
    case 26: {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            if (VehicleChallengeGlobal_IsSectionLocked__FUiUi(i, level))
                return i - 1;
        }
        return -1;
    }
    default:
        return -1;
    }
}
