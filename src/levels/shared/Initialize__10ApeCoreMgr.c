/* Initialize__10ApeCoreMgr -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the core services in order, stopping at the first one that fails, and
 * sets the frequency of the timer once the maths library is ready.
 */

/* The state of the core manager. */
typedef struct ApeCoreState {
    unsigned char initialized;              /* 0x00 */
} ApeCoreState;

extern ApeCoreState D_FE_00248040;
extern long long _8ApeTimer$s_freq;
extern void *memset(void *dst, int value, int size);
extern int Initialize__9ApeMemMgrv(void);
extern int Initialize__10ApeMathMgrv(void);
extern int Initialize__11ApeProfiler(void);
extern int Initialize__10ApeFileMgr(void);
extern int Initialize__11ApeInputMgr(void);
extern int Initialize__3IFFv(void);
extern int Initialize__16ApeCookedBuffers(void);
extern int func_FE_099B08(void);

int Initialize__10ApeCoreMgr(void)
{
    int ok;

    memset(&D_FE_00248040, 0, sizeof(D_FE_00248040));
    D_FE_00248040.initialized = 1;
    ok = 1;
    if (Initialize__9ApeMemMgrv() == 0)
        return 0;
    if (Initialize__10ApeMathMgrv() == 0)
        return 0;
    _8ApeTimer$s_freq = 300000000;
    if (Initialize__11ApeProfiler() == 0)
        return 0;
    if (Initialize__10ApeFileMgr() == 0)
        return 0;
    if (Initialize__11ApeInputMgr() == 0)
        return 0;
    if (Initialize__3IFFv() == 0)
        return 0;
    if (Initialize__16ApeCookedBuffers() == 0)
        return 0;
    if (func_FE_099B08() == 0)
        ok = 0;
    return ok;
}
