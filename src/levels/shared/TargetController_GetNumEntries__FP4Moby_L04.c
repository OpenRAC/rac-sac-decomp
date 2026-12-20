/* TargetController_GetNumEntries__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the entries in the 16-entry child table, each entry being two
 * words, whose first word is nonzero.
 *
 * Adapted from rac5-sm-decomp src/levels/17_multiplayer_02/LEVEL_17_16A7E0.c.
 */

int TargetController_GetNumEntries__FP4Moby(char *object)
{
    int *p = *(int **)(object + 0x58);
    int count = 0;
    unsigned int i = 0;

    do {
        if (*p != 0)
            count++;
        i++;
        p += 2;
    } while (i < 16);
    return count;
}
