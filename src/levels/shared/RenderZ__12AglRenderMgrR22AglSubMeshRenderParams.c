/* RenderZ__12AglRenderMgrR22AglSubMeshRenderParams -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the Z render diagnostic.
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct ApeLog;
struct AglRenderMgr;
struct AglSubMeshRenderParams;

extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00129840[];
extern const char D_FE_001298B8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderZ__12AglRenderMgrR22AglSubMeshRenderParams(struct AglRenderMgr *self,
    struct AglSubMeshRenderParams *params)
{
    Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00129840, 0x42, D_FE_001298B8);
}
