/* RenderMesh__Q222Shader_SAC_Environment25AglShader_SAC_EnvironmentR22AglSubMeshRenderParams -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the SAC environment mesh render diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_00251C51;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137568[];
extern const char D_FE_00137600[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderMesh__Q222Shader_SAC_Environment25AglShader_SAC_EnvironmentR22AglSubMeshRenderParams(void *self, void *params)
{
    if (!D_FE_00251C51) {
        D_FE_00251C51 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137568, 0x4F, D_FE_00137600);
    }
}
