/* agxTextureCreate__FR10AgxTextureUiUiUi16AgxTextureFormatbPP11_AgxSurface -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the texture-create diagnostic once; later calls do nothing.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Serialize__Q216Shader_SelfLight26AglShaderProfile_SelfLightP11AglMaterialRQ33IFF8Material6Header.c.
 */
struct ApeLog;

extern signed char D_FE_002566D9;
extern struct ApeLog D_FE_00126D78;
extern const char D_FE_00127570[];
extern const char D_FE_00127598[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

void agxTextureCreate__FR10AgxTextureUiUiUi16AgxTextureFormatbPP11_AgxSurface(void *texture, unsigned int width, unsigned int height, unsigned int depth, int format, int mipped, void **surface)
{
    if (!D_FE_002566D9) {
        D_FE_002566D9 = 1;
        Printf__6ApeLogPCce(&D_FE_00126D78, D_FE_00127570, 0x12, D_FE_00127598);
    }
}
