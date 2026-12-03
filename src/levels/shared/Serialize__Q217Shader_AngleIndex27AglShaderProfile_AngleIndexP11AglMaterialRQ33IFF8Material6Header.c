/* Log the serialization diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_251C48;
extern struct ApeLog D_FE_135148;
extern const char D_FE_137060[];
extern const char D_FE_137178[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int Serialize__Q217Shader_AngleIndex27AglShaderProfile_AngleIndexP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_251C48) {
        D_FE_251C48 = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_137060, 0x4C, D_FE_137178);
    }
    return 0;
}
