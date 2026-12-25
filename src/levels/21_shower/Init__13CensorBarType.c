/* Init__13CensorBarType -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two materials, one per draw layer, that the censor bars use.
 */

extern int g_ParticleTextureHandles[];
extern unsigned int D_L21_0028F1D8;
extern unsigned int D_L21_0028F1DC;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

void Init__13CensorBarType(void *self)
{
    D_L21_0028F1D8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        9, g_ParticleTextureHandles[318], 0, 0, 1, 1, 0, 1, 10, 0);
    D_L21_0028F1DC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        17, g_ParticleTextureHandles[318], 0, 0, 1, 1, 0, 1, 10, 0);
}
