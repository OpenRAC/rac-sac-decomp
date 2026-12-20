/* RenderMesh__Q214Shader_EnvMapS17AglShader_EnvMapSR22AglSubMeshRenderParams -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the environment-map mesh render diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_00251C3A;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136A30[];
extern const char D_FE_00136AC8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderMesh__Q214Shader_EnvMapS17AglShader_EnvMapSR22AglSubMeshRenderParams(void *self, void *params)
{
    if (!D_FE_00251C3A) {
        D_FE_00251C3A = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136A30, 0x4D, D_FE_00136AC8);
    }
}
