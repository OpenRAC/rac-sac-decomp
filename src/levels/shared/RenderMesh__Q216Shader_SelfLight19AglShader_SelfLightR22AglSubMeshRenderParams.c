/* RenderMesh__Q216Shader_SelfLight19AglShader_SelfLightR22AglSubMeshRenderParams -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a "not implemented" diagnostic the first time it is called.
 */

struct ApeLog;
struct AglShader_SelfLight;
struct AglSubMeshRenderParams;

extern signed char D_FE_00251C3D;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136B80[];
extern const char D_FE_00136C68[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void RenderMesh__Q216Shader_SelfLight19AglShader_SelfLightR22AglSubMeshRenderParams(
    struct AglShader_SelfLight *self, struct AglSubMeshRenderParams *params)
{
    if (!D_FE_00251C3D) {
        D_FE_00251C3D = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136B80, 0x83, D_FE_00136C68);
    }
}
