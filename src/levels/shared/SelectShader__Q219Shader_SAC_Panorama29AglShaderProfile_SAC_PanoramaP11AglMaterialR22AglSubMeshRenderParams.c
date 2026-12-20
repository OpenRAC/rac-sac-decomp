/* SelectShader__Q219Shader_SAC_Panorama29AglShaderProfile_SAC_PanoramaP11AglMaterialR22AglSubMeshRenderParams -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the shader selection diagnostic once, using a static flag to suppress
 * repeats, and returns 0.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */

extern signed char D_FE_002569AE;
extern char D_FE_00135148[];
extern const char D_FE_00137808[];
extern const char D_FE_00137998[];
extern void Printf__6ApeLogPCce(void *log, const char *format, ...);

int SelectShader__Q219Shader_SAC_Panorama29AglShaderProfile_SAC_PanoramaP11AglMaterialR22AglSubMeshRenderParams(void *profile, void *material, void *params)
{
    if (!D_FE_002569AE) {
        D_FE_002569AE = 1;
        Printf__6ApeLogPCce(D_FE_00135148, D_FE_00137808, 0x31, D_FE_00137998);
    }
    return 0;
}
