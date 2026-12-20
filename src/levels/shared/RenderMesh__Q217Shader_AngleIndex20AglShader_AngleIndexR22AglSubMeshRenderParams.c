/* RenderMesh__Q217Shader_AngleIndex20AglShader_AngleIndexR22AglSubMeshRenderParams -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the mesh-render diagnostic once; later calls do nothing.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */
struct ApeLog;

extern signed char D_FE_00251C46;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137060[];
extern const char D_FE_001370E0[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderMesh__Q217Shader_AngleIndex20AglShader_AngleIndexR22AglSubMeshRenderParams(void *self, void *params)
{
    if (!D_FE_00251C46) {
        D_FE_00251C46 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137060, 0x49, D_FE_001370E0);
    }
}
