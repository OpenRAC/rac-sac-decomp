/* RenderMesh__Q212Shader_Water15AglShader_WaterR22AglSubMeshRenderParams -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the water-shader mesh-render diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_00251C44;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136F30[];
extern const char D_FE_00137000[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderMesh__Q212Shader_Water15AglShader_WaterR22AglSubMeshRenderParams(void *self, void *params)
{
    if (!D_FE_00251C44) {
        D_FE_00251C44 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136F30, 0x4F, D_FE_00137000);
    }
}
