/* BeginMaterial__Q222Shader_SAC_Environment25AglShader_SAC_EnvironmentP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a one-time diagnostic the first time it runs; later calls do nothing.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;
struct AglShader_SAC_Environment;
struct AglMaterial;

extern signed char D_FE_00251C50;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137568[];
extern const char D_FE_001375A8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void BeginMaterial__Q222Shader_SAC_Environment25AglShader_SAC_EnvironmentP11AglMaterial(
    struct AglShader_SAC_Environment *self, struct AglMaterial *material)
{
    if (!D_FE_00251C50) {
        D_FE_00251C50 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137568, 0x4E, D_FE_001375A8);
    }
}
