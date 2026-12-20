/* GLOBAL_SetFlagBitU16__FUiUsUc -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores one bit of a halfword flag field, taken from a table at an
 * offset relative to the global state block.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_027548.c.
 */

extern char *pGV;

void GLOBAL_SetFlagBitU16__FUiUsUc(unsigned int offset, unsigned short value, unsigned char index)
{
    unsigned short *slot = (unsigned short *)(pGV + (offset + 0x4E0));
    unsigned int bit = 1 << index;
    unsigned short keep = ~bit;
    *slot = (*slot & keep) | ((value << index) & bit);
}
