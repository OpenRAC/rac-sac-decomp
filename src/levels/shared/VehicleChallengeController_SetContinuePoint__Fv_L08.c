/* VehicleChallengeController_SetContinuePoint__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the current value of the challenge timer, as a whole number, for the
 * next start of the controller.
 */

extern float D_L08_001F06AC;
extern unsigned int D_L08_001F06B4;

void VehicleChallengeController_SetContinuePoint__Fv(void)
{
    D_L08_001F06B4 = (unsigned int)D_L08_001F06AC;
}
