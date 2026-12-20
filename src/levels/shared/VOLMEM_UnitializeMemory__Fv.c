/* VOLMEM_UnitializeMemory__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the registered volume-memory shutdown callback, if any; returns whether one ran.
 */

extern char *g_pMcpGlobals;

int VOLMEM_UnitializeMemory__Fv(void)
{
    int (*fn)(void) = *(int (**)(void))(g_pMcpGlobals + 0x18C);

    if (fn) {
        fn();
        return 1;
    }
    return 0;
}
