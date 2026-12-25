/* DamPlaneGas_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the gas type and registers the particle system the gas is drawn with.
 */

typedef struct MobyType MobyType;

extern int D_L27_002B9C10;
extern MobyType *D_L27_0020BA40;
extern int D_L27_0020BA48;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int PESTICIDE_RegisterParticleSystem__FUi(unsigned int material);

void DamPlaneGas_InitType__FP8MobyType(MobyType *type)
{
    D_L27_0020BA40 = type;
    D_L27_0020BA48 = PESTICIDE_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, D_L27_002B9C10, 0, 0, 0, 1, 0, 1, 0, 0));
}
