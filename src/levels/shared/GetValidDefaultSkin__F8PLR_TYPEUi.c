/* GetValidDefaultSkin__F8PLR_TYPEUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default skin of a player type, taking the variant that goes
 * with the given skin when there is one.
 */

int GetValidDefaultSkin__F8PLR_TYPEUi(int type, unsigned int skin)
{
    if (type == 0) {
        if (skin == 0x15)
            return 0x2;
        return 0x1;
    }
    if (type == 1) {
        if (skin == 0xF)
            return 0xC;
        return 0xB;
    }
    if (type == 2) {
        if (skin == 0x1B)
            return 0x17;
        return 0x12;
    }
    if (type == 3) {
        if (skin == 0x1B)
            return 0x17;
        return 0x16;
    }
    return 0;
}
