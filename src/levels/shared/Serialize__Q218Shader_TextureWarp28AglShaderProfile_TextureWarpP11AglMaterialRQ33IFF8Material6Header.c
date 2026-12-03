/* Log the serialization diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_251C3E;
extern struct ApeLog D_FE_135148;
extern const char D_FE_136CD0[];
extern const char D_FE_136D08[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int Serialize__Q218Shader_TextureWarp28AglShaderProfile_TextureWarpP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_251C3E) {
        D_FE_251C3E = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_136CD0, 0x2A, D_FE_136D08);
    }
    return 0;
}
