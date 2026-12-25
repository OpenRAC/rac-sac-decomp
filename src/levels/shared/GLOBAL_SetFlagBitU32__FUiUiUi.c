/* GLOBAL_SetFlagBitU32__FUiUiUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores one bit of a flag word, found at a byte offset in the flag table at
 * 0x4E0 of the global variables.
 */

extern char *pGV;

void GLOBAL_SetFlagBitU32__FUiUiUi(unsigned int offset, unsigned int value, unsigned int index)
{
    unsigned int *slot = (unsigned int *)(pGV + (offset + 0x4E0));
    unsigned int bit = 1 << index;

    *slot = (*slot & ~bit) | ((value << index) & bit);
}
