/* GadgetBotChallengeLabelStart__Fi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps the level id of a gadget-bot challenge to its first label; other
 * levels give -1.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VehicleChallengeLabelStart__Fi.c.
 */

int GadgetBotChallengeLabelStart__Fi(int level)
{
    switch (level) {
    case 0x4:
        return 0x11FC;
    case 0x14:
        return 0x1202;
    case 0x1C:
        return 0x1208;
    default:
        return -1;
    }
}
