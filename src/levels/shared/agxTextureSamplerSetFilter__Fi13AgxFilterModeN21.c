/* agxTextureSamplerSetFilter__Fi13AgxFilterModeN21 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the texture sampler filter diagnostic once; the arguments are unused.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

/* The function's static "done" flag (retail name
 * _50agxTextureSamplerSetFilter__Fi13AgxFilterModeN21.0$done, not a C identifier). */
extern signed char D_FE_002566D7;

extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00126EC0[];
extern const char D_FE_001274D0[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(int sampler, int mode, int a, int b)
{
    if (!D_FE_002566D7) {
        D_FE_002566D7 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00126EC0, 0x14B, D_FE_001274D0);
    }
}
