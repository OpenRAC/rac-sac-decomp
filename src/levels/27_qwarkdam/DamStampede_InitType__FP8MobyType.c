/* DamStampede_InitType__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the dust material of the dam stampede and registers its particle
 * system.
 */

struct MobyType;

extern int D_L27_002B9C10;
extern int D_L27_0020BB14;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int primType);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void DamStampede_InitType__FP8MobyType(struct MobyType *type)
{
    D_L27_0020BB14 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, D_L27_002B9C10, 0, 0, 1, 1, 0, 1, 0, 0));
}
