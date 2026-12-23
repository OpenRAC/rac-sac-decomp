/* SmokeBomb_TypeInit__FP8MobyType -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the smoke bomb's smoke, flash and streak particle systems and
 * creates its extra material.
 */

extern int D_L01_0026C9D8;
extern int D_L01_0026C9DC;
extern int D_L01_0026C9E0;
extern char D_L01_0026C9E8[];
extern char D_L01_0026CA38[];
extern unsigned int D_L01_003B2898;
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_ClankSmokeGrenadeRegister__FUi(unsigned int material);
extern void GENPAR_ClankSmokeGrenadeRefreshConfig__FP30GENPAR_ClankSmokeGrenadeConfigUi(void *config, unsigned int material);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(void *config);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

void SmokeBomb_TypeInit__FP8MobyType(void *type)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x14, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L01_0026C9DC = GENPAR_ClankSmokeGrenadeRegister__FUi(material);
    GENPAR_ClankSmokeGrenadeRefreshConfig__FP30GENPAR_ClankSmokeGrenadeConfigUi(D_L01_0026C9E8, material);

    D_L01_0026C9D8 = FLASH_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x15, g_ParticleTextureHandles[89], 0, 1, 1, 1, 0, 3, 10, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(D_L01_0026CA38);

    D_L01_0026C9E0 = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0));

    D_L01_003B2898 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[24], 0, 0, 0, 1, 0, 1, 0, 0);
}
