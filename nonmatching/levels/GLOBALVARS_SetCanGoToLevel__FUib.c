/* GLOBALVARS_SetCanGoToLevel__FUib -- 68 bytes. FE.REL 0x009140 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA; 7 of 17 words differ.
 * Logic and loads match, but the address computation is allocated
 * differently: retail builds the global base in one register and puts the
 * final flag pointer into the argument register that held the level index,
 * while the attempt allocates a fresh register for the flag pointer, so
 * base and pointer registers are swapped in several instructions. Mismatch
 * class: register allocation.
 *
 * Sets or clears the can-go-to bit in a level's flag byte inside the global
 * variables structure, returning zero for an out-of-range level and one
 * otherwise.
 *
 * Reopen after finding a sibling setter or getter on the same flag table
 * whose source shows how the index is combined with the table address,
 * since the forms tried here (including direct indexing) all keep the
 * pointer in a fresh register.
 */
/* Provenance: LEVEL_01:0x0276A8 -- sets or clears bit 1 of a flag byte at index in a table.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0276A8.c.
 */
typedef struct GLOBALVARS {
    char pad_000[0xDC0];
    unsigned char levelFlags[100]; /* 0xDC0 */
} GLOBALVARS;

extern GLOBALVARS *pGV;

int GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int enabled)
{
    unsigned char *flag;

    if (level >= 100)
        return 0;
    flag = pGV->levelFlags;
    flag += level;
    if (enabled)
        *flag |= 2;
    else
        *flag &= ~2;
    return 1;
}
