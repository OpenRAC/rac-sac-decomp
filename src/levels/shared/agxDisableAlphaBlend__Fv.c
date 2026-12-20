/* agxDisableAlphaBlend__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the alpha-blend disable diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_002566E9;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00127960[];
extern const char D_FE_00127A10[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxDisableAlphaBlend__Fv(void)
{
    if (!D_FE_002566E9) {
        D_FE_002566E9 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00127960, 0x3C, D_FE_00127A10);
    }
}
