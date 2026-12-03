/* Log the shader selection diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct AglSubMeshRenderParams;

extern signed char D_FE_251C4E;
extern struct ApeLog D_FE_135148;
extern const char D_FE_137260[];
extern const char D_FE_1373C8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int SelectShader__Q214Shader_Outline24AglShaderProfile_OutlineP11AglMaterialR22AglSubMeshRenderParams(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct AglSubMeshRenderParams *render_params)
{
    if (!D_FE_251C4E) {
        D_FE_251C4E = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_137260, 0x51, D_FE_1373C8);
    }
    return 0;
}
