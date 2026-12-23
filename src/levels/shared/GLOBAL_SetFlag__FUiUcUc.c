/* GLOBAL_SetFlag__FUiUcUc -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the bits of the third argument and sets those of the second in one
 * byte of the flag table of the saved globals.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_027480.c.
 */

extern unsigned char *pGV;

void GLOBAL_SetFlag__FUiUcUc(int index, unsigned char set, unsigned char clear)
{
    unsigned char *base = pGV;
    unsigned char *cell;
    cell = base + 0x4E0;
    cell = cell + index;
    *cell = set | (*cell & ~clear);
}
