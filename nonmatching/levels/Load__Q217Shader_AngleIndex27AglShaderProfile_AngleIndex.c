/* Load__Q217Shader_AngleIndex27AglShaderProfile_AngleIndex -- 72 bytes. FE.REL 0x0BFC38 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * changed call contract (extra parameters against the mangled signature):
 * `Load__Q217Shader_AngleIndex27AglShaderProfile_AngleIndex(void *profile,
 * void *material, void *header)`. The mangled name is a member Load with no
 * arguments. The extra `material` and `header` were copied from a Serialize
 * function..
 *
 * Logs the load diagnostic once, using a static flag to suppress repeats.
 *
 * Adapted from rac-sac-decomp
 * src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
extern signed char D_FE_00251C47;
extern char D_FE_00135148[];
extern const char D_FE_00137060[];
extern const char D_FE_00137138[];
extern void Printf__6ApeLogPCce(void *log, const char *format, ...);

void Load__Q217Shader_AngleIndex27AglShaderProfile_AngleIndex(void *profile, void *material, void *header)
{
    if (!D_FE_00251C47) {
        D_FE_00251C47 = 1;
        Printf__6ApeLogPCce(D_FE_00135148, D_FE_00137060, 0x4B, D_FE_00137138);
    }
}
