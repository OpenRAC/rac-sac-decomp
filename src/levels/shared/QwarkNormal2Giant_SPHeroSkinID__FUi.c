/* QwarkNormal2Giant_SPHeroSkinID__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the giant Qwark skin that corresponds to a normal Qwark skin; any
 * other id gives the first giant skin.
 */

int QwarkNormal2Giant_SPHeroSkinID__FUi(unsigned int skin)
{
    switch ((int)skin) {
    case 0x12:
        return 0x16;
    case 0x13:
        return 0x17;
    case 0x14:
        return 0x18;
    case 0x15:
        return 0x19;
    default:
        return 0x16;
    }
}
