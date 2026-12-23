/* ArenaMolotovCocktail_InitParticles__Fv -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the fire and smoke particle systems of the molotov cocktail and
 * fills in the configuration of each one.
 */

typedef struct GENPAR_FireConfig {
    char pad_00[0x40];
} GENPAR_FireConfig;

typedef struct GENPAR_CrateSmokeOuterConfig GENPAR_CrateSmokeOuterConfig;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_FireRegister__FUi(unsigned int material);
extern void GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(GENPAR_FireConfig *config, unsigned int material);
extern int GENPAR_CrateSmokeOuterRegister__FUi(unsigned int material);
extern void GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(
    GENPAR_CrateSmokeOuterConfig *config, unsigned int material);

extern int D_L03_003DC7C0;                              /* fire systems */
extern int D_L03_003DC7C4;
extern int D_L03_003DC7C8;
extern int D_L03_003DC7CC;
extern int D_L03_003DC7D0;
extern int D_L03_003DC7D4;                              /* smoke system */
extern GENPAR_FireConfig D_L03_00294DD8;
extern GENPAR_FireConfig D_L03_00294E18;
extern GENPAR_FireConfig D_L03_00294E58;
extern GENPAR_FireConfig D_L03_00294E98;
extern GENPAR_FireConfig D_L03_00294ED8;
extern GENPAR_CrateSmokeOuterConfig D_L03_00294F18;

void ArenaMolotovCocktail_InitParticles__Fv(void)
{
    unsigned int flameMaterial;
    unsigned int smokeMaterial;
    unsigned int burstMaterial;
    unsigned int glowMaterial;
    unsigned int groundMaterial;
    unsigned int trailMaterial;

    flameMaterial = DRAW_SetMaterialTexHandle__FUii(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0xD, 0x54, 0, 0, 0, 1, 0, 3, 10, 0),
        g_ParticleTextureHandles[84]);
    D_L03_003DC7C0 = GENPAR_FireRegister__FUi(flameMaterial);
    GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L03_00294DD8, flameMaterial);

    smokeMaterial = DRAW_SetMaterialTexHandle__FUii(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, 0x54, 0, 0, 0, 1, 1, 3, 10, 0),
        g_ParticleTextureHandles[84]);
    D_L03_003DC7D4 = GENPAR_CrateSmokeOuterRegister__FUi(smokeMaterial);
    GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(&D_L03_00294F18, smokeMaterial);

    burstMaterial = DRAW_SetMaterialTexHandle__FUii(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, 0x54, 0, 0, 0, 1, 1, 3, 10, 0),
        g_ParticleTextureHandles[84]);
    D_L03_003DC7C4 = GENPAR_FireRegister__FUi(burstMaterial);
    GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L03_00294E18, burstMaterial);

    glowMaterial = DRAW_SetMaterialTexHandle__FUii(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0xB, 0x54, 0, 0, 0, 1, 1, 3, 10, 0),
        g_ParticleTextureHandles[84]);
    D_L03_003DC7C8 = GENPAR_FireRegister__FUi(glowMaterial);
    GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L03_00294E58, glowMaterial);

    groundMaterial = DRAW_SetMaterialTexHandle__FUii(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, 0x54, 0, 0, 0, 1, 1, 3, 10, 0),
        g_ParticleTextureHandles[84]);
    D_L03_003DC7CC = GENPAR_FireRegister__FUi(groundMaterial);
    GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L03_00294E98, groundMaterial);

    trailMaterial = DRAW_SetMaterialTexHandle__FUii(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, 0x54, 0, 0, 0, 1, 1, 3, 10, 0),
        g_ParticleTextureHandles[84]);
    D_L03_003DC7D0 = GENPAR_FireRegister__FUi(trailMaterial);
    GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L03_00294ED8, trailMaterial);
}
