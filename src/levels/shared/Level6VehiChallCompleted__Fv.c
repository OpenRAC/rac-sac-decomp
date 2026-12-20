/* Level6VehiChallCompleted__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * True when each of the three sections of vehicle challenge 0x11 has been
 * played at least once.
 */

extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section,
                                                              unsigned int challenge);

int Level6VehiChallCompleted__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(i, 0x11) == 0)
            return 0;
    }
    return 1;
}
