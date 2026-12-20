/* SCRNAUDIOVIS_UpdateMemcardData__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the game globals from the temporary settings, then requests an
 * autosave of the memory card when the flag byte is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SCRNCAMCTR_UpdateMemcardData__Fv.c.
 */

extern unsigned char D_L01_0025CF15;
extern char *pGV;
extern void GLOBALVARS_UpdateGameFromTempSetings__Fv(void);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int, int);

void SCRNAUDIOVIS_UpdateMemcardData__Fv(void)
{
    GLOBALVARS_UpdateGameFromTempSetings__Fv();
    if (D_L01_0025CF15 != 0)
        MEMCARDCLIENT_RequestAutoSave__Fib(*(int *)(pGV + 0xECC), 0);
}
