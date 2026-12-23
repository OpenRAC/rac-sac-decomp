/* GADGET_GetModDef__FUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a table entry when the index is nonzero and below 31.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_024A38.c.
 */

extern void *GADGET_g_ModList[];

void *GADGET_GetModDef__FUi(unsigned int index)
{
    if (index == 0)
        return 0;
    if (index < 31)
        return GADGET_g_ModList[index];
    return 0;
}
