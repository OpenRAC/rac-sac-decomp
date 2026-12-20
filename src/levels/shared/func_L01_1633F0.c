/* func_L01_1633F0 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the first three 36-byte entries of a table for the given value and
 * returns the index of the match, or -1 when none matches.
 *
 * Adapted from rac5-sm src/levels/01_pokitaru/LEVEL_01_000870.c.
 */

extern int D_L01_002B4ED0[];

int func_L01_1633F0(int value)
{
    unsigned int index = 0;
    int *entry = D_L01_002B4ED0;

    do {
        if (*entry != value) {
            ++index;
            entry += 9;
            continue;
        }
        return index;
    } while (index < 3);
    return -1;
}
