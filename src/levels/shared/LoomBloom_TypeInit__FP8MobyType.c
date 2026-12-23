/* LoomBloom_TypeInit__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the material of this object's particles and registers the particle
 * system that draws them.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L01_0026C4C0; /* particle system */

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int PESTICIDE_RegisterParticleSystem__FUi(unsigned int material);

void LoomBloom_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L01_0026C4C0 = PESTICIDE_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, g_ParticleTextureHandles[60], 0, 0, 0, 1, 0, 1, 0, 0));
}
