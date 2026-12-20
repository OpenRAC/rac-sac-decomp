/* VOLMEM_WaitForUnlock__FPcb -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards to the wait-for-unlock callback registered in the MCP globals, if any.
 */

typedef void (*VolmemWaitFn)(char *name, int wait);

typedef struct McpGlobals {
    char pad_00[0x1A8];
    VolmemWaitFn waitForUnlock; /* 0x1A8 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

void VOLMEM_WaitForUnlock__FPcb(char *name, int wait)
{
    VolmemWaitFn fn = g_pMcpGlobals->waitForUnlock;

    if (fn) {
        fn(name, wait);
    }
}
