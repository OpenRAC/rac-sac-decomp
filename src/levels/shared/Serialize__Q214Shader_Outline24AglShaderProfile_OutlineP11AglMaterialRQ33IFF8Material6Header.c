/* Log the serialization diagnostic once. */

struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_251C4D;
extern struct ApeLog D_FE_135148;
extern const char D_FE_137260[];
extern const char D_FE_137360[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int Serialize__Q214Shader_Outline24AglShaderProfile_OutlineP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_251C4D) {
        D_FE_251C4D = 1;
        Printf__6ApeLogPCce(&D_FE_135148, D_FE_137260, 0x50, D_FE_137360);
    }
    return 0;
}
