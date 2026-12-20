/* VOLMEM_IsLocked__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the volatile-memory lock query hook in the global MCP data, if one
 * is installed; reports unlocked otherwise.
 */

extern char *g_pMcpGlobals;

int VOLMEM_IsLocked__Fv(void)
{
    int (*query)(void) = *(int (**)(void))(g_pMcpGlobals + 0x1B4);

    if (query) {
        return query();
    }
    return 0;
}
