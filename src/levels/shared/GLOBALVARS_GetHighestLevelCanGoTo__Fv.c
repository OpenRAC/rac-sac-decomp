/* GLOBALVARS_GetHighestLevelCanGoTo__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the level-access table from the highest level down and returns the
 * first level flagged as reachable, or 1 when none is flagged.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_027720.c.
 */

extern char *pGV;

int GLOBALVARS_GetHighestLevelCanGoTo__Fv(void)
{
    int index;
    char *base = pGV + 0xDC0;

    for (index = 30; index != 0; index--)
        if ((base[index] & 2) != 0) return index;
    return 1;
}
