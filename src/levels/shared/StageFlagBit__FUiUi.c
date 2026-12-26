/* StageFlagBit__FUiUi -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the flag bit of a stage in the stage list of its mission. A stage that is not in
 * the list is looked up in the lists that follow.
 */

extern unsigned int D_L01_0025EE78[];
extern unsigned int D_L01_0025EE90[];
extern unsigned int D_L01_0025EED0[];
extern unsigned int D_L01_0025EEB8[];
extern unsigned int D_L01_0025EEE0[];

unsigned int StageFlagBit__FUiUi(unsigned int mission, unsigned int stage)
{
    unsigned int i;

    switch (mission) {
    case 5601:
        for (i = 0; i < 5; i++) {
            if (D_L01_0025EE78[i] == stage)
                return 1 << i;
        }
    case 5602:
        for (i = 0; i < 10; i++) {
            if (D_L01_0025EE90[i] == stage)
                return 1 << i;
        }
    case 5604:
        for (i = 0; i < 3; i++) {
            if (D_L01_0025EED0[i] == stage)
                return 1 << i;
        }
    case 5603:
        for (i = 0; i < 5; i++) {
            if (D_L01_0025EEB8[i] == stage)
                return 1 << i;
        }
    case 5605:
        for (i = 0; i < 8; i++) {
            if (D_L01_0025EEE0[i] == stage)
                return 1 << i;
        }
    }
    return 0;
}
