/* Shutdown__10ApeCoreMgr -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down the core services in order, stopping at the first one that fails,
 * and reports whether all of them succeeded.
 */

extern int func_FE_099B40(void);
extern int Shutdown__3IFFv(void);
extern int Shutdown__11ApeInputMgr(void);
extern int Shutdown__10ApeFileMgr(void);
extern int Shutdown__11ApeProfiler(void);
extern int Shutdown__10ApeMathMgrv(void);
extern int Shutdown__9ApeMemMgrv(void);

int Shutdown__10ApeCoreMgr(void)
{
    int ok = 1;

    if (func_FE_099B40() == 0)
        return 0;
    if (Shutdown__3IFFv() == 0)
        return 0;
    if (Shutdown__11ApeInputMgr() == 0)
        return 0;
    if (Shutdown__10ApeFileMgr() == 0)
        return 0;
    if (Shutdown__11ApeProfiler() == 0)
        return 0;
    if (Shutdown__10ApeMathMgrv() == 0)
        return 0;
    if (Shutdown__9ApeMemMgrv() == 0)
        ok = 0;
    return ok;
}
