/* agxSetDepthBias__Fff -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the depth bias diagnostic once, using a static flag to suppress
 * repeats.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

extern signed char D_FE_002566F1;
extern char D_FE_00126D78[];
extern const char D_FE_00127960[];
extern const char D_FE_00127B90[];
extern void Printf__6ApeLogPCce(void *log, const char *format, ...);

void agxSetDepthBias__Fff(float bias, float slope)
{
    if (!D_FE_002566F1) {
        D_FE_002566F1 = 1;
        Printf__6ApeLogPCce(D_FE_00126D78, D_FE_00127960, 0xB1, D_FE_00127B90);
    }
}
