/* func_L01_0491C8 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first of five two-word table entries whose key matches a key
 * read from a sub-record of the given record, or 0 when none matches.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_078CB8.c.
 */

extern int D_L01_002960A0[];

int *func_L01_0491C8(char *record)
{
    int *entry = D_L01_002960A0;
    int key = *(int *)(*(char **)(record + 0x40) + 0x30);
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (key == *entry)
            return entry;
        entry += 2;
    }
    return 0;
}
