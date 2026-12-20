/* SCRNCINEMATICS_GetDataIndex__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the cinematic data table for a matching entry and returns its
 * index, or -1 when no entry matches.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_000870.c.
 */

extern int D_L01_00265478[];

int SCRNCINEMATICS_GetDataIndex__FUi(unsigned int value)
{
    unsigned int index = 0;
    int *entry = D_L01_00265478;
    do {
        if (*entry != value) {
            ++index;
            entry += 4;
            continue;
        }
        return index;
    } while (index < 0x31);
    return -1;
}
