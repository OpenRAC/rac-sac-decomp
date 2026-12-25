/* VehicleSectionEnder_ChallengeWon__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports the current vehicle challenge of this level as finished.
 */

extern unsigned int G_levelId;
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void VehicleChallengeController_ChallengeFinished__FUiUi(unsigned int challenge, unsigned int level);

void VehicleSectionEnder_ChallengeWon__Fv(void)
{
    VehicleChallengeController_ChallengeFinished__FUiUi(VehicleChallengeController_GetCurrentChallenge__Fv(), G_levelId);
}
