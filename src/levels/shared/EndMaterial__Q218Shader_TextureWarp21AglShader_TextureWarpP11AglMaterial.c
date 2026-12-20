/* EndMaterial__Q218Shader_TextureWarp21AglShader_TextureWarpP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a one-time diagnostic the first time it runs; later calls do nothing.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;
struct AglShader_TextureWarp;
struct AglMaterial;

extern signed char D_FE_00251C41;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136CD0[];
extern const char D_FE_00136E20[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void EndMaterial__Q218Shader_TextureWarp21AglShader_TextureWarpP11AglMaterial(
    struct AglShader_TextureWarp *self, struct AglMaterial *material)
{
    if (!D_FE_00251C41) {
        D_FE_00251C41 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136CD0, 0x95, D_FE_00136E20);
    }
}
