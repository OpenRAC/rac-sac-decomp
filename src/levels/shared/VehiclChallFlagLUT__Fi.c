/* VehiclChallFlagLUT__Fi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps the level id of a vehicle challenge to its first flag; other levels
 * give -1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VehicleChallengeLabelStart__Fi.c.
 */

int VehiclChallFlagLUT__Fi(int level)
{
    switch (level) {
    case 0x8:
        return 0xB8;
    case 0x11:
        return 0xB9;
    case 0x1A:
        return 0xBA;
    default:
        return -1;
    }
}
