/* VehicleChallengeController_WasCompletionAcknowledged__Fv -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern unsigned char g_L17_1FA91C;

int VehicleChallengeController_WasCompletionAcknowledged__Fv(void)
{
    return g_L17_1FA91C ^ 1;
}
