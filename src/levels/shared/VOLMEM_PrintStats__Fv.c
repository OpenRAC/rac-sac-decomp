/* VOLMEM_PrintStats__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the registered volume-memory stats callback, if any; returns whether one ran.
 */

extern char *g_pMcpGlobals;

int VOLMEM_PrintStats__Fv(void)
{
    int (*fn)(void) = *(int (**)(void))(g_pMcpGlobals + 0x198);

    if (fn) {
        fn();
        return 1;
    }
    return 0;
}
