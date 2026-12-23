/* Klunk_InitType__FP8MobyType -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what every Klunk needs: the sparks, the fire of his rocket boots and the material
 * of his glowing antenna.
 */

typedef struct Moby Moby;
typedef struct GENPAR_ClankRocketBootConfig GENPAR_ClankRocketBootConfig;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                            /* 0x0C */
} MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int g_antennaGlowMat;
extern struct { int system; } D_L30_0025D8B8;
extern Moby *D_L30_0025D8B4;
extern GENPAR_ClankRocketBootConfig D_L30_0025D910;
extern GENPAR_ClankRocketBootConfig D_L30_0025D960;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern void GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi(GENPAR_ClankRocketBootConfig *config,
    unsigned int material);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void Klunk_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    D_L30_0025D8B8.system = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0));
    D_L30_0025D8B4 = type->mobys;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        24, g_ParticleTextureHandles[33], 0, 0, 1, 1, 0, 2, 10, 0);
    GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi(&D_L30_0025D910, material);
    GENPAR_ClankRocketBootRefreshConfig__FP28GENPAR_ClankRocketBootConfigUi(&D_L30_0025D960, material);
    g_antennaGlowMat = DRAW_SetMaterialTexHandle__FUii(g_antennaGlowMat, g_ParticleTextureHandles[187]);
}
