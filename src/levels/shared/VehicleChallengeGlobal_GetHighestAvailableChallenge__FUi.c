/* VehicleChallengeGlobal_GetHighestAvailableChallenge__FUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the last challenge of a level before the first locked one, or -1 when the
 * first is locked or the level has no vehicle challenges.
 */

extern int func_L01_163900(unsigned int level);
extern int VehicleChallengeGlobal_IsSectionLocked__FUiUi(unsigned int section, unsigned int level);

int VehicleChallengeGlobal_GetHighestAvailableChallenge__FUi(unsigned int level)
{
    unsigned int section;

    if (func_L01_163900(level) == -1)
        return -1;
    for (section = 0; section < 3; section++) {
        if (VehicleChallengeGlobal_IsSectionLocked__FUiUi(section, level))
            break;
    }
    return section - 1;
}
