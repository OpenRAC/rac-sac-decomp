/* BeginMaterial__Q217Shader_AngleIndex20AglShader_AngleIndexP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the angle-index material diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;
struct AglShader_AngleIndex;
struct AglMaterial;

extern signed char D_FE_00251C45;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137060[];
extern const char D_FE_00137090[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void BeginMaterial__Q217Shader_AngleIndex20AglShader_AngleIndexP11AglMaterial(struct AglShader_AngleIndex *self, struct AglMaterial *material)
{
    if (!D_FE_00251C45) {
        D_FE_00251C45 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137060, 0x48, D_FE_00137090);
    }
}
