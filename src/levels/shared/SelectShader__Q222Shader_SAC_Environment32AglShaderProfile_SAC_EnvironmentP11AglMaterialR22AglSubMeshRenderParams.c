/* Log the shader selection diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct AglSubMeshRenderParams;

extern signed char D_FE_251C54;
extern struct ApeLog D_FE_135148;
extern const char D_FE_137568[];
extern const char D_FE_137720[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int SelectShader__Q222Shader_SAC_Environment32AglShaderProfile_SAC_EnvironmentP11AglMaterialR22AglSubMeshRenderParams(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct AglSubMeshRenderParams *render_params)
{
    if (!D_FE_251C54) {
        D_FE_251C54 = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_137568, 0x53, D_FE_137720);
    }
    return 0;
}
