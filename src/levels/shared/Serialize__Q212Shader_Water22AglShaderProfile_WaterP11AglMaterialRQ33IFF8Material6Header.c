/* Log the serialization diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_251C42;
extern struct ApeLog D_FE_135148;
extern const char D_FE_136F30[];
extern const char D_FE_136F58[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int Serialize__Q212Shader_Water22AglShaderProfile_WaterP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_251C42) {
        D_FE_251C42 = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_136F30, 0x2A, D_FE_136F58);
    }
    return 0;
}
