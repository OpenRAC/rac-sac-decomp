/* FE.REL 0x009AA8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x009AD8 (76 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);

int GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(unsigned int level, unsigned int position)
{
    unsigned int level_index = level - 1;
    unsigned int bit = position + 4 * (level_index & 1) - 1;

    return (GLOBAL_GetFlagBit__FUiUc((level_index >> 1) + 0x28, bit) >> (bit & 31)) & 1U;
}
