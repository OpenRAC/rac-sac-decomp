/* Arena_IsChallengeLevel__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a level is one of the arena challenge levels.
 */

int Arena_IsChallengeLevel__FUi(unsigned int level)
{
    switch (level) {
    case 3:
    case 9:
    case 14:
    case 21:
    case 25:
        return 1;
    default:
        return 0;
    }
}
