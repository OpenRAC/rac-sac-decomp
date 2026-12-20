/* VehicleChallengeLabelStart__Fi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps a challenge id to a label code; ids other than the four known ones
 * give zero.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_18EC20.c.
 */
int VehicleChallengeLabelStart__Fi(int id)
{
    switch (id) {
    case 0x8:
        return 0x120C;
    case 0x11:
        return 0x1212;
    case 0x1A:
        return 0x1218;
    default:
        return 0;
    }
}
