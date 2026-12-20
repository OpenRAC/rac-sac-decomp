/* Level9VehiChallCompleted__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * True when each of the three sections of vehicle challenge 0x1A has been
 * played at least once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Level6VehiChallCompleted__Fv.c.
 */

extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section,
                                                              unsigned int challenge);

int Level9VehiChallCompleted__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(i, 0x1A) == 0)
            return 0;
    }
    return 1;
}
