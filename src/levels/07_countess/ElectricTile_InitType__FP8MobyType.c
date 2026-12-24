/* ElectricTile_InitType__FP8MobyType -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the materials and particle systems of the electric tiles: the arcs and the dust.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L07_0025B1B8;
extern int D_L07_0025B1F4;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int ElectricLine_Register__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void ElectricTile_InitType__FP8MobyType(struct MobyType *type)
{
    D_L07_0025B1B8 = ElectricLine_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        13, g_ParticleTextureHandles[168], 0, 0, 1, 1, 0, 3, 4, 0));
    D_L07_0025B1F4 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        13, g_ParticleTextureHandles[76], 0, 0, 1, 1, 0, 3, 10, 0));
}
