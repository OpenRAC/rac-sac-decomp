/* BeginMaterial__Q216Shader_SelfLight19AglShader_SelfLightP11AglMaterial -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs a "not implemented" diagnostic the first time it is called.
 */

struct ApeLog;
struct AglShader_SelfLight;
struct AglMaterial;

extern signed char D_FE_00251C3C;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136B80[];
extern const char D_FE_00136C18[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void BeginMaterial__Q216Shader_SelfLight19AglShader_SelfLightP11AglMaterial(
    struct AglShader_SelfLight *self, struct AglMaterial *material)
{
    if (!D_FE_00251C3C) {
        D_FE_00251C3C = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136B80, 0x41, D_FE_00136C18);
    }
}
