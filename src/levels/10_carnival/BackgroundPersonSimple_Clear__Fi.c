/* BackgroundPersonSimple_Clear__Fi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the bit of one background person in the mask of cleared ones.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName_LEVEL_01.c.
 */

struct Flags {
    char pad[0x24];
    unsigned int bits;
};

extern struct Flags D_L10_003B6768;

void BackgroundPersonSimple_Clear__Fi(int bit)
{
    D_L10_003B6768.bits |= 1 << bit;
}
