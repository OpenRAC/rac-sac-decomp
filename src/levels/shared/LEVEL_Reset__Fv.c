/* LEVEL_Reset__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restarts the level from its original state: the saved records and the global
 * variables go back to their first values, and every moby is initialized anew.
 */

extern unsigned char g_moby_resetInit;

extern void LEVEL_ResetBogBackup__Fv(void);
extern void LEVEL_ResetGlobalVars__Fv(void);
extern void LEVEL_Restart__Fv(void);

void LEVEL_Reset__Fv(void)
{
    LEVEL_ResetBogBackup__Fv();
    LEVEL_ResetGlobalVars__Fv();
    g_moby_resetInit = 1;
    LEVEL_Restart__Fv();
    g_moby_resetInit = 0;
}
