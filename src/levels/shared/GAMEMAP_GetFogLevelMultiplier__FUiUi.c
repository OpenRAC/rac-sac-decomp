/* GAMEMAP_GetFogLevelMultiplier__FUiUi -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the slot of the map fog of a level. Two levels have a second map.
 */

unsigned int GAMEMAP_GetFogLevelMultiplier__FUiUi(unsigned int level, unsigned int map)
{
    switch (level) {
    case 1:
        switch (map) {
        case 0:
        default:
            return 0;
        case 1:
            return 1;
        }
    case 4:
        switch (map) {
        case 0:
        default:
            return 2;
        case 1:
            return 3;
        }
    case 10:
        return 4;
    case 11:
        return 5;
    case 13:
        return 6;
    case 16:
        return 7;
    case 19:
        return 8;
    case 20:
        return 9;
    case 22:
        return 10;
    case 23:
        return 11;
    case 28:
        return 12;
    case 29:
        return 13;
    default:
        return 0;
    }
}
