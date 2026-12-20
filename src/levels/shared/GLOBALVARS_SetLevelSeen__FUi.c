/* GLOBALVARS_SetLevelSeen__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks a level index as seen in the global flag table when the index is
 * in range and the seen-order recorder accepts it.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_027620.c.
 */

extern unsigned char *pGV;
extern int GLOBALVARS_RecordLevelSeenOrder__FUi(unsigned int index);

int GLOBALVARS_SetLevelSeen__FUi(unsigned int index)
{
    unsigned char *p;

    if (index >= 100)
        return 0;
    if (GLOBALVARS_RecordLevelSeenOrder__FUi(index)) {
        p = pGV + 0xdc0;
        p[index] |= 1;
        return 1;
    }
    return 0;
}
