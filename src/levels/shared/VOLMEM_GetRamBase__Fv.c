/* VOLMEM_GetRamBase__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the volume-memory RAM base through the registered provider, or 0 when none is registered.
 */

typedef int (*VolMemFunc)(void);

extern char *g_pMcpGlobals;

int VOLMEM_GetRamBase__Fv(void)
{
    VolMemFunc func = *(VolMemFunc *)(g_pMcpGlobals + 0x1A0);

    return func ? func() : 0;
}
