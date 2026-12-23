/* GLOBALVARS_HasLevelBeenSeen__FUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns bit 0 of the status byte of a level, or 0 for an index of 100 or
 * more.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_027680.c.
 */

extern unsigned char *pGV;

unsigned char GLOBALVARS_HasLevelBeenSeen__FUi(unsigned int index)
{
    unsigned char *record;
    if (index >= 100)
        return 0;
    record = pGV + index;
    return record[0xDC0] & 1u;
}
