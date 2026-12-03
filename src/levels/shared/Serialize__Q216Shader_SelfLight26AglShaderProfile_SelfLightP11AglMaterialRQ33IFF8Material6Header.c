/* Log the serialization diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_251C3B;
extern struct ApeLog D_FE_135148;
extern const char D_FE_136B80[];
extern const char D_FE_136BB0[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_251C3B) {
        D_FE_251C3B = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_136B80, 0x2A, D_FE_136BB0);
    }
    return 0;
}
