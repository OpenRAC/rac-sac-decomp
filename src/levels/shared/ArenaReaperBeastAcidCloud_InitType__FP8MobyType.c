/* ArenaReaperBeastAcidCloud_InitType__FP8MobyType -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the two particle systems of the acid cloud, each with its own texture and
 * blend mode.
 */

typedef struct MobyType MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L03_00295070;
extern int D_L03_00295074;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void ArenaReaperBeastAcidCloud_InitType__FP8MobyType(MobyType *type)
{
    D_L03_00295070 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x15, g_ParticleTextureHandles[300], 0, 0, 1, 0, 0, 1, 5, 0));
    D_L03_00295074 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x16, g_ParticleTextureHandles[301], 0, 0, 1, 0, 0, 3, 5, 0));
}
