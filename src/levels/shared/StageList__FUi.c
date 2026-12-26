/* StageList__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the list of the stages of the mission of the given number.
 */

extern int D_L01_0025EE78[];
extern int D_L01_0025EE90[];
extern int D_L01_0025EED0[];
extern int D_L01_0025EEB8[];
extern int D_L01_0025EEE0[];

int *StageList__FUi(unsigned int mission)
{
    switch (mission) {
    case 5601:
        return D_L01_0025EE78;
    case 5602:
        return D_L01_0025EE90;
    case 5604:
        return D_L01_0025EED0;
    case 5603:
        return D_L01_0025EEB8;
    case 5605:
        return D_L01_0025EEE0;
    default:
        return 0;
    }
}
