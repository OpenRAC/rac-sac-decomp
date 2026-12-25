/* GLOBALVARS_GetSectionTimingDifficulty__FUcUc -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the timing difficulty recorded for a section of a segment, -1 while
 * it is unset.
 */

typedef struct GlobalVars {
    char pad_00[0x4AD];
    signed char timingDifficulty[3][12];    /* 0x4AD */
} GlobalVars;

extern GlobalVars *pGV;

int GLOBALVARS_GetSectionTimingDifficulty__FUcUc(unsigned char segment, unsigned char section)
{
    return pGV->timingDifficulty[segment][section];
}
