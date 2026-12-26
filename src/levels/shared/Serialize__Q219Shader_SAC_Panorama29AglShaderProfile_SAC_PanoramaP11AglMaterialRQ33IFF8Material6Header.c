/* Serialize__Q219Shader_SAC_Panorama29AglShaderProfile_SAC_PanoramaP11AglMaterialRQ33IFF8Material6Header -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports once that this material profile cannot be saved, and writes nothing.
 */

struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_002569AD;
extern const char D_FE_00135148[];
extern const char D_FE_00137808[];
extern const char D_FE_00137928[];
extern void Printf__6ApeLogPCce(const char *format, ...);

int Serialize__Q219Shader_SAC_Panorama29AglShaderProfile_SAC_PanoramaP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_002569AD) {
        D_FE_002569AD = 1;
        Printf__6ApeLogPCce(D_FE_00135148, D_FE_00137808, 0x2E, D_FE_00137928);
    }
    return 0;
}
