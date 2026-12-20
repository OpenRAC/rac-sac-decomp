/* BeginMaterial__Q214Shader_Outline17AglShader_OutlineP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the outline material begin diagnostic once.
 *
 * Adapted from sac src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;
struct AglShader_Outline;
struct AglMaterial;

extern signed char D_FE_00251C4A;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137260[];
extern const char D_FE_00137290[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void BeginMaterial__Q214Shader_Outline17AglShader_OutlineP11AglMaterial(struct AglShader_Outline *self, struct AglMaterial *material)
{
    if (!D_FE_00251C4A) {
        D_FE_00251C4A = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137260, 0x4C, D_FE_00137290);
    }
}
