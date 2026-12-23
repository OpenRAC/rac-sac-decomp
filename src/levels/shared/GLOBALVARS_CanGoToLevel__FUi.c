/* GLOBALVARS_CanGoToLevel__FUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns bit 1 of the status byte of a level, or 0 for an index of 100 or
 * more.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0276F0.c.
 */

extern unsigned char *pGV;

unsigned char GLOBALVARS_CanGoToLevel__FUi(unsigned int index)
{
    if (index >= 100)
        return 0;
    return (*(pGV + index + 0xDC0) >> 1) & 1u;
}
