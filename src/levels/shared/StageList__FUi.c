/* StageList__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the list of the stages of the mission of the given number.
 */

extern int L_25EE78[];
extern int L_25EE90[];
extern int L_25EED0[];
extern int L_25EEB8[];
extern int L_25EEE0[];

int *StageList__FUi(unsigned int mission)
{
    switch (mission) {
    case 5601:
        return L_25EE78;
    case 5602:
        return L_25EE90;
    case 5604:
        return L_25EED0;
    case 5603:
        return L_25EEB8;
    case 5605:
        return L_25EEE0;
    default:
        return 0;
    }
}
