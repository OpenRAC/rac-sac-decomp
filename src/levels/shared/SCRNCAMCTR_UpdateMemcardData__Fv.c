/* SCRNCAMCTR_UpdateMemcardData__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests an autosave of the memory card when the flag byte is set.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C0A38.c.
 */

extern unsigned char D_L01_0025D466;
extern char *pGV;
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int, int);

void SCRNCAMCTR_UpdateMemcardData__Fv(void)
{
    if (D_L01_0025D466 != 0)
        MEMCARDCLIENT_RequestAutoSave__Fib(*(int *)(pGV + 0xECC), 0);
}
