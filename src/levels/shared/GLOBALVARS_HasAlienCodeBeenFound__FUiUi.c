/* GLOBALVARS_HasAlienCodeBeenFound__FUiUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests one bit of a global flag word selected from two indices.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0284A8.c.
 */

extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int, unsigned char);

unsigned int GLOBALVARS_HasAlienCodeBeenFound__FUiUi(unsigned int first, unsigned int second)
{
    unsigned int idx = first - 1;
    unsigned int bit = second + (idx & 1) * 4 - 1;
    unsigned int value = GLOBAL_GetFlagBit__FUiUc((idx >> 1) + 0x38, bit & 0xff);
    return (value >> bit) & 1;
}
