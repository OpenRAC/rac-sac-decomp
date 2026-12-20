/* GLOBALVARS_HasLevelBeenBeaten__FUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the seen-flag of the level after the given index, for indices
 * in the first thirty levels; other indices report false.
 */

extern int GLOBALVARS_HasLevelBeenSeen__FUi(unsigned int level);

int GLOBALVARS_HasLevelBeenBeaten__FUi(unsigned int level)
{
    if (level - 1 < 0x1E)
        return GLOBALVARS_HasLevelBeenSeen__FUi(level + 1);
    return 0;
}
