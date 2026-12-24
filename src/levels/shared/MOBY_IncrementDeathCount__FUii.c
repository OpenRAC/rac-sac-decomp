/* MOBY_IncrementDeathCount__FUii -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the raised death count of a moby in the packed table of the current
 * level, which keeps two four-bit counts per byte. Counts of 15 stay there.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_082880.c.
 */

typedef struct {
    char pad_00000[0x18760];
    unsigned char deathCounts[1][0x80]; /* 0x18760, one row per level */
} GlobalVars;

extern int G_levelId;
extern GlobalVars *pGV;

void MOBY_IncrementDeathCount__FUii(unsigned int index, int count)
{
    unsigned char *entry;

    if (index >= 0x100)
        return;
    if (count < 15)
        count++;
    entry = &pGV->deathCounts[G_levelId][index >> 1];
    if (index & 1)
        *entry = (*entry & 0x0F) | (count << 4);
    else
        *entry = (*entry & 0xF0) | count;
}
