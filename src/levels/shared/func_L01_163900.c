/* func_L01_163900 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the first three 0x18-byte records of a table for a matching first
 * word and returns the record index, or -1 when none matches.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_000870.c.
 */

extern int D_L01_002B4F40[];

int func_L01_163900(int value)
{
    unsigned int index = 0;
    int *entry = D_L01_002B4F40;

    do {
        if (*entry != value) {
            ++index;
            entry += 6;
            continue;
        }
        return index;
    } while (index < 3);
    return -1;
}
