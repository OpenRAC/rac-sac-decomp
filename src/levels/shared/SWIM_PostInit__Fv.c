/* SWIM_PostInit__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two spark sprite particle systems used for the splashes of the swimmer.
 */

extern int g_ParticleTextureHandles[];
extern int D_L03_00296A88;
extern int D_L03_00296A8C;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SparkSpriteNew_RegisterParticleSystem__FUi(unsigned int material);

void SWIM_PostInit__Fv(void)
{
    D_L03_00296A88 = SparkSpriteNew_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x14, g_ParticleTextureHandles[53], 0, 0, 0, 1, 0, 1, 0, 0));
    D_L03_00296A8C = SparkSpriteNew_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x14, g_ParticleTextureHandles[125], 0, 0, 0, 1, 0, 1, 0, 0));
}
