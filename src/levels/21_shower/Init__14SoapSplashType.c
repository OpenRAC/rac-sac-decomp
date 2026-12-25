/* Init__14SoapSplashType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of soap splashes and registers the dust particle system
 * that draws their foam.
 * The parameter self is ignored.
 */

extern char D_L21_003D52C8[];               /* troupe of soap splashes */
extern const char D_L21_002D1318[];         /* its actor type */
extern int D_L21_0034783C;                  /* foam texture */
extern int D_L21_0028FB68;                  /* foam particle system */

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void Init__14SoapSplashType(void *self)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L21_003D52C8, D_L21_002D1318);
    D_L21_0028FB68 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, D_L21_0034783C, 0, 0, 1, 1, 0, 3, 10, 0));
}
