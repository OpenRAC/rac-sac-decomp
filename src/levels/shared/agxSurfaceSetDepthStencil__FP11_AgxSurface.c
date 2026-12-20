/* agxSurfaceSetDepthStencil__FP11_AgxSurface -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a one-time diagnostic the first time it is called; the surface
 * argument is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct _AgxSurface;
struct ApeLog;

extern signed char D_FE_002566E1;
extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012A4E8[];
extern const char D_FE_0012A688[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxSurfaceSetDepthStencil__FP11_AgxSurface(struct _AgxSurface *self)
{
    if (!D_FE_002566E1) {
        D_FE_002566E1 = 1;
        Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012A4E8, 0x3C, D_FE_0012A688);
    }
}
