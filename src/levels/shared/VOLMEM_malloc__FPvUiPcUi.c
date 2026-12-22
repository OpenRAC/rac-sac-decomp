/* VOLMEM_malloc__FPvUiPcUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates volume memory through the registered provider; returns 0 when none
 * is registered.
 */

typedef void *(*VolumeAllocFn)(void *heap, unsigned int size, char *name, unsigned int alignment);

typedef struct McpGlobals {
    char pad_00[0x1B8];
    VolumeAllocFn volumeAlloc;      /* 0x1B8 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

void *VOLMEM_malloc__FPvUiPcUi(void *heap, unsigned int size, char *name, unsigned int alignment)
{
    if (g_pMcpGlobals->volumeAlloc == 0)
        return 0;
    return g_pMcpGlobals->volumeAlloc(heap, size, name, alignment);
}
