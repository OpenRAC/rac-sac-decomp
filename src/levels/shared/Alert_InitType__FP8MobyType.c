/* Alert_InitType__FP8MobyType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the three materials of the alert notifications: the arrow and the
 * two icons.
 */

extern int g_ParticleTextureHandles[];
extern unsigned int D_L01_003B16F8;
extern unsigned int D_L01_003B16FC;
extern unsigned int D_L01_003B1700;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);

void Alert_InitType__FP8MobyType(struct MobyType *type)
{
    D_L01_003B16F8 =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x1D, g_ParticleTextureHandles[307], 1, 0, 1, 1, 0, 1, 10, 2);
    D_L01_003B1700 =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x1E, g_ParticleTextureHandles[303], 0, 0, 1, 1, 0, 1, 10, 2);
    D_L01_003B16FC =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x1E, g_ParticleTextureHandles[225], 0, 0, 1, 1, 0, 1, 10, 2);
}
