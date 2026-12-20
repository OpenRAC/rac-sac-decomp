/* VOLMEM_calloc__FPvUiUiPcUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards to the calloc callback registered in the MCP globals; returns null when none is set.
 */

typedef void *(*VolmemCallocFn)(void *heap, unsigned int count, unsigned int size, char *file, unsigned int line);

typedef struct McpGlobals {
    char pad_00[0x1BC];
    VolmemCallocFn calloc; /* 0x1BC */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

void *VOLMEM_calloc__FPvUiUiPcUi(void *heap, unsigned int count, unsigned int size, char *file, unsigned int line)
{
    VolmemCallocFn fn = g_pMcpGlobals->calloc;
    void *result;

    if (fn == 0) {
        result = 0;
    } else {
        result = fn(heap, count, size, file, line);
    }
    return result;
}
