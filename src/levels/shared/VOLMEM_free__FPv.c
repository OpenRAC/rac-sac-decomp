/* VOLMEM_free__FPv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards to the free callback registered in the MCP globals; returns 0 when none is set, else 1.
 */

typedef void (*VolmemFreeFn)(void *ptr);

typedef struct McpGlobals {
    char pad_00[0x1C4];
    VolmemFreeFn free; /* 0x1C4 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

int VOLMEM_free__FPv(void *ptr)
{
    VolmemFreeFn fn = g_pMcpGlobals->free;
    int result;

    if (fn == 0) {
        result = 0;
    } else {
        fn(ptr);
        result = 1;
    }
    return result;
}
