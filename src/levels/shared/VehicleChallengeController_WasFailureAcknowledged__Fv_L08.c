/* VehicleChallengeController_WasFailureAcknowledged__Fv -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern unsigned char g_L17_1FA91D;

int VehicleChallengeController_WasFailureAcknowledged__Fv(void)
{
    return g_L17_1FA91D ^ 1;
}
