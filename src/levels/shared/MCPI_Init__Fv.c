/* MCPI_Init__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the memory card globals when their block exists and returns
 * whether it did.
 */

extern char *g_pMcpGlobals;
extern void MCPI_InitializeMcpGlobals__Fv(void);

int MCPI_Init__Fv(void)
{
    if (g_pMcpGlobals != 0) {
        MCPI_InitializeMcpGlobals__Fv();
        return 1;
    }
    return 0;
}
