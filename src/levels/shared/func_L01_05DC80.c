/* func_L01_05DC80 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks a table of 0x80-byte entries and counts the flagged ones into two
 * halfword counters in the state block.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_07D1C8.c.
 */
void func_L01_05DC80(char *state) {
    char *entry = *(char **)(state + 0x0c);
    char *end = entry + *(int *)(state + 0x3c) * 0x80;
    *(short *)(state + 0x4c) = 0;
    *(short *)(state + 0x4e) = 0;
    while (entry != end) {
        if (*(unsigned int *)(entry + 0x64) & 1)
            (*(short *)(state + 0x4c))++;
        if (*(unsigned int *)(entry + 0x64) & 6)
            (*(short *)(state + 0x4e))++;
        entry += 0x80;
    }
}
