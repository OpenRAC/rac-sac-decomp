/* RenderZBegin__12AglRenderMgr -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the z-begin diagnostic once; later calls do nothing.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */
struct ApeLog;

extern signed char D_FE_00225344;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00129840[];
extern const char D_FE_00129888[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderZBegin__12AglRenderMgr(void *self)
{
    if (!D_FE_00225344) {
        D_FE_00225344 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00129840, 0x18, D_FE_00129888);
    }
}
