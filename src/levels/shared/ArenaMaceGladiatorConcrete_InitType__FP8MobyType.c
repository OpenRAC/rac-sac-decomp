/* ArenaMaceGladiatorConcrete_InitType__FP8MobyType -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the ribbon system and the debris particle system of the concrete lumps
 * that the mace gladiator throws up.
 */

typedef struct MobyType MobyType;

typedef struct RibbonSystem {
    int id;                         /* 0x00 */
} RibbonSystem;

extern int g_ParticleTextureHandles[];
extern RibbonSystem g_aMGConcrete_ribbonSys;
extern int D_L03_00294D58;

extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);

void ArenaMaceGladiatorConcrete_InitType__FP8MobyType(MobyType *type)
{
    g_aMGConcrete_ribbonSys.id =
        RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            0x10, g_ParticleTextureHandles[10], 0, 0, 0, 0, 3);
    D_L03_00294D58 = DEBRIS_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x13, g_ParticleTextureHandles[50], 0, 1, 1, 1, 0, 1, 10, 2));
}
