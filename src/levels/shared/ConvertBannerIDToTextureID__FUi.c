/* ConvertBannerIDToTextureID__FUi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the texture number of a banner of the galactic map.
 */

int ConvertBannerIDToTextureID__FUi(unsigned int banner)
{
    switch (banner) {
    case 4:
        return 1;
    case 3:
        return 2;
    case 5:
        return 3;
    case 6:
        return 4;
    case 7:
        return 5;
    case 8:
        return 6;
    case 9:
        return 7;
    case 10:
        return 8;
    case 11:
        return 9;
    case 12:
        return 10;
    case 2:
        return 11;
    case 1:
        return 12;
    default:
        return 1;
    }
}
