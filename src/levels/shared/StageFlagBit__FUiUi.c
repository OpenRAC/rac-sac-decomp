/* StageFlagBit__FUiUi -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the flag bit of a stage in the stage list of its mission. A stage that is not in
 * the list is looked up in the lists that follow.
 */

extern unsigned int L_25EE78[];
extern unsigned int L_25EE90[];
extern unsigned int L_25EED0[];
extern unsigned int L_25EEB8[];
extern unsigned int L_25EEE0[];

unsigned int StageFlagBit__FUiUi(unsigned int mission, unsigned int stage)
{
    unsigned int i;

    switch (mission) {
    case 5601:
        for (i = 0; i < 5; i++) {
            if (L_25EE78[i] == stage)
                return 1 << i;
        }
    case 5602:
        for (i = 0; i < 10; i++) {
            if (L_25EE90[i] == stage)
                return 1 << i;
        }
    case 5604:
        for (i = 0; i < 3; i++) {
            if (L_25EED0[i] == stage)
                return 1 << i;
        }
    case 5603:
        for (i = 0; i < 5; i++) {
            if (L_25EEB8[i] == stage)
                return 1 << i;
        }
    case 5605:
        for (i = 0; i < 8; i++) {
            if (L_25EEE0[i] == stage)
                return 1 << i;
        }
    }
    return 0;
}
