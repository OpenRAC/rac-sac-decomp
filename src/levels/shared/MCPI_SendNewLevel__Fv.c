/* MCPI_SendNewLevel__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the new-level request flag in the MCP globals and wakes the
 * waiting thread.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0B8258.c.
 */

extern char *g_pMcpGlobals;
extern int WakeupThread(int thread);

int MCPI_SendNewLevel__Fv(void)
{
    *(int *)(g_pMcpGlobals + 0x28) = 1;
    WakeupThread(*(int *)(g_pMcpGlobals + 0x10));
    return 0;
}
