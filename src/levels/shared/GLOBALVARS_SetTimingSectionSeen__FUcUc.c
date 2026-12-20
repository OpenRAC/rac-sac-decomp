/* GLOBALVARS_SetTimingSectionSeen__FUcUc -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * If the section's timing difficulty is still unset, records the global
 * timing difficulty for it in the global vars table.
 */

extern char *pGV;

extern int GLOBALVARS_GetSectionTimingDifficulty__FUcUc(unsigned char section, unsigned char difficulty);
extern unsigned char GLOBALVARS_GetGlobalTimingDifficulty__Fv(void);

void GLOBALVARS_SetTimingSectionSeen__FUcUc(unsigned char section, unsigned char difficulty)
{
    if (GLOBALVARS_GetSectionTimingDifficulty__FUcUc(section, difficulty) == -1) {
        unsigned char global = GLOBALVARS_GetGlobalTimingDifficulty__Fv();
        char *p = pGV + (section * 12 + difficulty);
        p[0x4AD] = global;
    }
}
