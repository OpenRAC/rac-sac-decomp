/* ArenaAmoeboidSmall_TypeInit__FP8MobyType -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the material for the type's streak particles and registers the
 * particle system that draws them.
 */

typedef struct MobyType MobyType;

extern unsigned int D_L03_003505FC;
extern int D_L03_00294A98;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

void ArenaAmoeboidSmall_TypeInit__FP8MobyType(MobyType *type)
{
    D_L03_00294A98 = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L03_003505FC, 0, 0, 1, 0, 1, 1, 5, 0));
}
