/* VOLMEM_UnlockForUse__FPc -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the name to the registered unlock callback, if any.
 */

extern char *g_pMcpGlobals;

void VOLMEM_UnlockForUse__FPc(char *name)
{
    void (*fn)(char *) = *(void (**)(char *))(g_pMcpGlobals + 0x1B0);

    if (fn) {
        fn(name);
    }
}
