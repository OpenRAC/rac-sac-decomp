/* VOLMEM_HeapSize__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the volatile-memory heap size through the callback stored in the
 * MCP globals, or 0 when no callback is registered.
 */

extern char *g_pMcpGlobals;

int VOLMEM_HeapSize__Fv(void)
{
    int (*heapSize)(void) = *(int (**)(void))(g_pMcpGlobals + 0x194);

    if (heapSize != 0) {
        return heapSize();
    }
    return 0;
}
