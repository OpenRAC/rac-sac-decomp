/* GLOBAL_SetFlagBit__FUiUcUc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces one bit of a byte in the global flag table.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0274D0.c.
 */
typedef struct GLOBALVARS_s GLOBALVARS_s;

struct GLOBALVARS_s {
    unsigned char pad[0x4E0];
    unsigned char flags[0x100];
};

extern GLOBALVARS_s *pGV;

void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit)
{
    int mask = 1 << bit;

    pGV->flags[index] &= ~mask;
    pGV->flags[index] |= (value << bit) & mask;
}
