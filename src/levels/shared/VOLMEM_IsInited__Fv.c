/* VOLMEM_IsInited__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the callback stored in the MCP globals whether volatile memory is
 * initialized; returns 0 when no callback is registered.
 */

extern char *g_pMcpGlobals;

int VOLMEM_IsInited__Fv(void)
{
    int (*isInited)(void) = *(int (**)(void))(g_pMcpGlobals + 0x1A4);

    if (isInited != 0) {
        return isInited();
    }
    return 0;
}
