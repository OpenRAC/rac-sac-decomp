/* VOLMEM_memalign__FPvUiUiPcUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the aligned-allocation request to the function registered in the
 * global block at offset 0x1C0, returning its result, or 0 when none is registered.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/VOLMEM_FreeMemSize__Fv.c.
 */

typedef void *(*VolMemAlignFunc)(void *, unsigned int, unsigned int, char *, unsigned int);

extern char *g_pMcpGlobals;

void *VOLMEM_memalign__FPvUiUiPcUi(void *arg0, unsigned int arg1, unsigned int arg2,
                                   char *arg3, unsigned int arg4)
{
    VolMemAlignFunc func = *(VolMemAlignFunc *)(g_pMcpGlobals + 0x1C0);

    return func ? func(arg0, arg1, arg2, arg3, arg4) : 0;
}
