/* Load__Q219Shader_SAC_Panorama29AglShaderProfile_SAC_Panorama -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the SAC panorama load diagnostic once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

struct ApeLog;

extern signed char D_FE_002569AC;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137808[];
extern const char D_FE_001378E8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void Load__Q219Shader_SAC_Panorama29AglShaderProfile_SAC_Panorama(void)
{
    if (!D_FE_002569AC) {
        D_FE_002569AC = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137808, 0x2B, D_FE_001378E8);
    }
}
