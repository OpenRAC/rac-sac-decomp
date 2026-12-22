/* Load__Q217Shader_AngleIndex27AglShaderProfile_AngleIndex -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs once that the angle index shader profile cannot be loaded.
 */

struct ApeLog;
extern signed char D_FE_00251C47;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137060[];
extern const char D_FE_00137138[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void Load__Q217Shader_AngleIndex27AglShaderProfile_AngleIndex(void *self)
{
    if (!D_FE_00251C47) {
        D_FE_00251C47 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137060, 0x4B, D_FE_00137138);
    }
}
