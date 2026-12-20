/* agxTextureSamplerSetWrap__Fi14AgxAddressModeT1 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the texture sampler wrap diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_002566D8;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00126EC0[];
extern const char D_FE_00127528[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(int unit, int wrapS, int wrapT)
{
    if (!D_FE_002566D8) {
        D_FE_002566D8 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00126EC0, 0x157, D_FE_00127528);
    }
}
