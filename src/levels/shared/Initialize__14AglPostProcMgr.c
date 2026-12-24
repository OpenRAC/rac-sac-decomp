/* Initialize__14AglPostProcMgr -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the post-processing manager and its surfaces once.
 */

extern unsigned char _18AglPostProcMgrBase$s_PostProcInitialized;
extern void Initialize__18AglPostProcMgrBase(void);
extern void InitSurfaces__14AglPostProcMgr(void);

void Initialize__14AglPostProcMgr(void)
{
    if (!_18AglPostProcMgrBase$s_PostProcInitialized) {
        Initialize__18AglPostProcMgrBase();
        InitSurfaces__14AglPostProcMgr();
    }
}
