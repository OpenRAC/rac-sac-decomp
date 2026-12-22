/* CurrentBannerID__FUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the banner of the galactic map that belongs to a level.
 */

int CurrentBannerID__FUi(unsigned int level)
{
    switch (level) {
    case 3:
    case 9:
    case 14:
    case 21:
    case 25:
        return 4;
    case 1:
    case 2:
        return 3;
    case 4:
    case 5:
        return 5;
    case 7:
    case 8:
        return 6;
    case 10:
    case 11:
    case 12:
        return 7;
    case 13:
    case 15:
        return 8;
    case 16:
    case 17:
    case 18:
        return 9;
    case 19:
    case 20:
        return 10;
    case 22:
    case 23:
    case 24:
        return 11;
    case 26:
    case 27:
        return 12;
    case 28:
    case 29:
    case 30:
        return 2;
    case 31:
        return 1;
    default:
        return 0;
    }
}
