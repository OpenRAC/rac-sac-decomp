/* Log the serialization diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_251C53;
extern struct ApeLog D_FE_135148;
extern const char D_FE_137568[];
extern const char D_FE_1376A8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int Serialize__Q222Shader_SAC_Environment32AglShaderProfile_SAC_EnvironmentP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_251C53) {
        D_FE_251C53 = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_137568, 0x52, D_FE_1376A8);
    }
    return 0;
}
