/* Log the shader selection diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct AglSubMeshRenderParams;

extern signed char D_FE_251C49;
extern struct ApeLog D_FE_135148;
extern const char D_FE_137060[];
extern const char D_FE_1371E0[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int SelectShader__Q217Shader_AngleIndex27AglShaderProfile_AngleIndexP11AglMaterialR22AglSubMeshRenderParams(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct AglSubMeshRenderParams *render_params)
{
    if (!D_FE_251C49) {
        D_FE_251C49 = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_137060, 0x4D, D_FE_1371E0);
    }
    return 0;
}
