/* RenderMesh__Q214Shader_Outline17AglShader_OutlineR22AglSubMeshRenderParams -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unimplemented stub: logs a diagnostic the first time it is called.
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;
struct AglShader_Outline;
struct AglSubMeshRenderParams;

/* the function-local static "done" flag; its symbol name is not a C identifier */
extern signed char D_FE_00251C4B;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137260[];
extern const char D_FE_001372D8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderMesh__Q214Shader_Outline17AglShader_OutlineR22AglSubMeshRenderParams(
    struct AglShader_Outline *self, struct AglSubMeshRenderParams *params)
{
    if (!D_FE_00251C4B) {
        D_FE_00251C4B = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137260, 0x4D, D_FE_001372D8);
    }
}
