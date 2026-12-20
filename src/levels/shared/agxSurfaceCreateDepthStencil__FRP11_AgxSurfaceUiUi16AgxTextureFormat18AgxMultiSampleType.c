/* agxSurfaceCreateDepthStencil__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the depth-stencil creation diagnostic once; the arguments are not used.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_002566DE;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_001276A8[];
extern const char D_FE_00127750[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxSurfaceCreateDepthStencil__FRP11_AgxSurfaceUiUi16AgxTextureFormat18AgxMultiSampleType(
    void *surface, unsigned int width, unsigned int height, int format, int samples)
{
    if (!D_FE_002566DE) {
        D_FE_002566DE = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_001276A8, 0x1D, D_FE_00127750);
    }
}
