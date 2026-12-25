/* Init__17DeathSparklesType -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the three particle systems of the death sparkles with their
 * materials.
 */

extern int g_ParticleTextureHandles[];
extern unsigned int D_L03_00296D64;
extern unsigned int D_L03_00296D68;
extern unsigned int D_L03_00296D6C;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int SparkSpriteNew_RegisterParticleSystem__FUi(unsigned int material);

void Init__17DeathSparklesType(void *self)
{
    D_L03_00296D64 = SparkSpriteNew_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            19, g_ParticleTextureHandles[126], 0, 0, 1, 1, 0, 3, 10, 0));
    D_L03_00296D68 = SparkSpriteNew_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            18, g_ParticleTextureHandles[126], 0, 0, 1, 1, 0, 3, 10, 0));
    D_L03_00296D6C = SparkSpriteNew_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            18, g_ParticleTextureHandles[288], 0, 0, 1, 1, 0, 3, 10, 0));
}
