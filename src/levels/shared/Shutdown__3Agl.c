/* Shutdown__3Agl -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down each Agl manager in turn, then reports success.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Shutdown__8ApeWorld.c.
 */

extern void Shutdown__12AglRenderMgr(void);
extern void Shutdown__25AglDeferredDestructionMgr(void);
extern void Shutdown__11AglLightMgr(void);
extern void Shutdown__10AglPrimMgr(void);
extern void Shutdown__14AglTopologyMgr(void);
extern void Shutdown__13AglSubMeshMgr(void);
extern void Shutdown__14AglMaterialMgr(void);
extern void Shutdown__13AglTextureMgr(void);
extern void _Shutdown__3Agl(void);

int Shutdown__3Agl(void)
{
    Shutdown__12AglRenderMgr();
    Shutdown__25AglDeferredDestructionMgr();
    Shutdown__11AglLightMgr();
    Shutdown__10AglPrimMgr();
    Shutdown__14AglTopologyMgr();
    Shutdown__13AglSubMeshMgr();
    Shutdown__14AglMaterialMgr();
    Shutdown__13AglTextureMgr();
    _Shutdown__3Agl();
    return 1;
}
