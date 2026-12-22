/* Arena_GetRemapedLevelID__FUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the arena index of an arena challenge level.
 */

int Arena_GetRemapedLevelID__FUi(unsigned int level)
{
    switch (level) {
    case 3:
        return 0;
    case 9:
        return 1;
    case 14:
        return 2;
    case 21:
        return 3;
    case 25:
        return 4;
    default:
        return 0;
    }
}
