/* VehicleObstacleWhirlpool_TypeInit__FP8MobyType -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two splash materials of the whirlpool, registers a particle
 * generator for each and reserves the memory they are drawn with.
 */

typedef struct MobyType MobyType;

typedef struct GENPAR_WhirlpoolSplashConfig {
    char pad_00[0x48];
} GENPAR_WhirlpoolSplashConfig; /* 0x48 */

extern int g_ParticleTextureHandles[];
extern int D_L17_001FAA68;
extern int D_L17_001FAA6C;
extern GENPAR_WhirlpoolSplashConfig D_L17_001FAA70;
extern GENPAR_WhirlpoolSplashConfig D_L17_001FAAB8;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_WhirlpoolSplashRegister__FUi(unsigned int material);
extern void GENPAR_WhirlpoolSplashRefreshConfig__FP28GENPAR_WhirlpoolSplashConfigUi(GENPAR_WhirlpoolSplashConfig *config, unsigned int material);
extern void DRAW_ReserveMemory__FUiUiUi(unsigned int unk0, unsigned int size, unsigned int unk2);

void VehicleObstacleWhirlpool_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int firstMaterial;
    unsigned int secondMaterial;

    firstMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 1, 10, 0);
    D_L17_001FAA68 = GENPAR_WhirlpoolSplashRegister__FUi(firstMaterial);
    GENPAR_WhirlpoolSplashRefreshConfig__FP28GENPAR_WhirlpoolSplashConfigUi(&D_L17_001FAA70, firstMaterial);
    secondMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[125], 0, 0, 1, 1, 0, 1, 10, 0);
    D_L17_001FAA6C = GENPAR_WhirlpoolSplashRegister__FUi(secondMaterial);
    GENPAR_WhirlpoolSplashRefreshConfig__FP28GENPAR_WhirlpoolSplashConfigUi(&D_L17_001FAAB8, secondMaterial);
    DRAW_ReserveMemory__FUiUiUi(0, 0x80000, 0);
}
