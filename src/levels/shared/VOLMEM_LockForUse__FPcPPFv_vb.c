/* VOLMEM_LockForUse__FPcPPFv_vb -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the lock request to the volatile-memory lock hook in the global
 * MCP data, if one is installed.
 */

extern char *g_pMcpGlobals;

void VOLMEM_LockForUse__FPcPPFv_vb(char *owner, void (**release)(void), int flag)
{
    void (*lock)(char *, void (**)(void), int) =
        *(void (**)(char *, void (**)(void), int))(g_pMcpGlobals + 0x1AC);

    if (lock) {
        lock(owner, release, flag);
    }
}
