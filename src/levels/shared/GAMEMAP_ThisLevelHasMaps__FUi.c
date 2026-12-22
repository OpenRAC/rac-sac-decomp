/* GAMEMAP_ThisLevelHasMaps__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a level has a game map.
 */

int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level)
{
    switch (level) {
    case 1:
    case 4:
    case 10:
    case 11:
    case 13:
    case 16:
    case 19:
    case 20:
    case 22:
    case 23:
    case 28:
    case 29:
    case 30:
        return 1;
    default:
        return 0;
    }
}
