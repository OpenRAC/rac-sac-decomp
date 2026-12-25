/* GLOBALVARS_SetNextLoadLevel__Fi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the level to load next. Level 32 is replaced by level 30, and zero or
 * a negative number means none (-1).
 */

typedef struct GlobalVars {
    char pad_00[0xED0];
    int nextLoadLevel;              /* 0xED0 */
} GlobalVars;

extern GlobalVars *pGV;

void GLOBALVARS_SetNextLoadLevel__Fi(int level)
{
    if (level == 32)
        pGV->nextLoadLevel = 30;
    else if (level > 0)
        pGV->nextLoadLevel = level;
    else
        pGV->nextLoadLevel = -1;
}
