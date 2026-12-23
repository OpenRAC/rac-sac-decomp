/* QwarkGiant2Normal_SPHeroSkinID__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the normal Qwark skin that corresponds to a giant Qwark skin; any
 * other id gives the first normal skin.
 */

int QwarkGiant2Normal_SPHeroSkinID__FUi(unsigned int skin)
{
    switch ((int)skin) {
    case 0x16:
        return 0x12;
    case 0x17:
        return 0x13;
    case 0x18:
        return 0x14;
    case 0x19:
        return 0x15;
    default:
        return 0x12;
    }
}
