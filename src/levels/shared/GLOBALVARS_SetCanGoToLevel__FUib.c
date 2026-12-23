/* GLOBALVARS_SetCanGoToLevel__FUib -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the flag that lets the player travel to a level.
 * Returns 0 when the level number is out of range.
 */

typedef struct GlobalVars {
    char pad_000[0xDC0];
    unsigned char levelFlags[100];  /* 0xDC0 */
} GlobalVars;

extern GlobalVars *pGV;

static __inline__ unsigned char *At(unsigned char *flags, unsigned int index)
{
    return flags + index;
}

unsigned char GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int enable)
{
    unsigned char *flags;

    if (level >= 100)
        return 0;
    flags = At(pGV->levelFlags, level);
    if (enable)
        *flags |= 2;
    else
        *flags &= ~2;
    return 1;
}
