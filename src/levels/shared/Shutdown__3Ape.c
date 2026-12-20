/* Shutdown__3Ape -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down the engine subsystems in order, stopping at the first one that
 * fails, and reports whether the system shutdown succeeded.
 */

extern int Shutdown__8ApeWorld(void);
extern int Shutdown__3Agl(void);
extern int Shutdown__10ApeCoreMgr(void);
extern int SystemShutdown__10ApeCoreMgr(void);

int Shutdown__3Ape(void)
{
    int ok = 1;

    if (Shutdown__8ApeWorld() == 0)
        return 0;
    if (Shutdown__3Agl() == 0)
        return 0;
    if (Shutdown__10ApeCoreMgr() == 0)
        return 0;
    if (SystemShutdown__10ApeCoreMgr() == 0)
        ok = 0;
    return ok;
}
