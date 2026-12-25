/* FlameWall_TypeInit__FP8MobyType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two materials of the flame wall and registers a fire particle
 * system for each of them.
 */

typedef struct MobyType MobyType;

typedef struct GENPAR_FlameWallFireConfig {
    char pad_00[0x50];
} GENPAR_FlameWallFireConfig;

extern int g_ParticleTextureHandles[];
extern int D_L30_0025D2F8;
extern int D_L30_0025D2FC;
extern GENPAR_FlameWallFireConfig D_L30_0025D300;
extern GENPAR_FlameWallFireConfig D_L30_0025D350;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_FlameWallFireRegister__FUi(unsigned int material);
extern void GENPAR_FlameWallFireRefreshConfig__FP26GENPAR_FlameWallFireConfigUi(GENPAR_FlameWallFireConfig *config, unsigned int material);

void FlameWall_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int material;
    unsigned int secondMaterial;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, g_ParticleTextureHandles[87], 0, 1, 1, 1, 0, 3, 10, 0);
    D_L30_0025D2F8 = GENPAR_FlameWallFireRegister__FUi(material);
    GENPAR_FlameWallFireRefreshConfig__FP26GENPAR_FlameWallFireConfigUi(&D_L30_0025D300, material);
    secondMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, g_ParticleTextureHandles[102], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L30_0025D2FC = GENPAR_FlameWallFireRegister__FUi(secondMaterial);
    GENPAR_FlameWallFireRefreshConfig__FP26GENPAR_FlameWallFireConfigUi(&D_L30_0025D350, secondMaterial);
}
