/* Acidbomb_InitType__FP8MobyType -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the two particle systems of the acid bomb, the spinning trail and
 * the splat decal, each with its own material, and keeps their indices.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L30_0025CC80;                  /* spinner particle system */
extern int D_L30_0025CC84;                  /* splat particle system */

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int MootatorSpinner_Register__FUi(unsigned int material);
extern int AcidSplat_Register__FUi(unsigned int material);

void Acidbomb_InitType__FP8MobyType(struct MobyType *type)
{
    D_L30_0025CC80 = MootatorSpinner_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x1D, g_ParticleTextureHandles[304], 0, 1, 0, 1, 0, 3, 0, 0));
    D_L30_0025CC84 = AcidSplat_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            10, g_ParticleTextureHandles[292], 0, 1, 0, 1, 0, 1, 6, 0));
}
