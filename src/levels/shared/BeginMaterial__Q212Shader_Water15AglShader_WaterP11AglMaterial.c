/* BeginMaterial__Q212Shader_Water15AglShader_WaterP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the water material begin diagnostic once.
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;
struct AglMaterial;
struct AglShader_Water;

extern signed char D_FE_00251C43;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136F30[];
extern const char D_FE_00136FB8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void BeginMaterial__Q212Shader_Water15AglShader_WaterP11AglMaterial(struct AglShader_Water *self, struct AglMaterial *material)
{
    if (!D_FE_00251C43) {
        D_FE_00251C43 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136F30, 0x3F, D_FE_00136FB8);
    }
}
