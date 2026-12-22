/* NumStageFlags__FUi -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many stages the mission of the given number has.
 */

int NumStageFlags__FUi(unsigned int mission)
{
    switch (mission) {
    case 5601:
    case 5603:
        return 5;
    case 5602:
        return 10;
    case 5604:
        return 3;
    case 5605:
        return 8;
    default:
        return 0;
    }
}
