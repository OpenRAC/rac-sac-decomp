/* BeginMaterial__Q218Shader_TextureWarp21AglShader_TextureWarpP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the texture-warp begin-material diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;
struct AglShader_TextureWarp;
struct AglMaterial;

extern signed char D_FE_00251C3F;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136CD0[];
extern const char D_FE_00136D78[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void BeginMaterial__Q218Shader_TextureWarp21AglShader_TextureWarpP11AglMaterial(
    struct AglShader_TextureWarp *self, struct AglMaterial *material)
{
    if (!D_FE_00251C3F) {
        D_FE_00251C3F = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136CD0, 0x49, D_FE_00136D78);
    }
}
