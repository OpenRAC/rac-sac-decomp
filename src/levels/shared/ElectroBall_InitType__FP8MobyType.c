/* ElectroBall_InitType__FP8MobyType -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the two electric arc systems of the electro ball, each with its own material made from the
 * same particle texture.
 */

typedef struct MobyType MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L03_00295530;
extern unsigned int D_L03_002954E8;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);

void ElectroBall_InitType__FP8MobyType(MobyType *type)
{
    D_L03_00295530 = Electric_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[8], 0, 1, 1, 0, 1, 1, 0, 0));
    D_L03_002954E8 = Electric_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[8], 0, 1, 1, 0, 1, 1, 0, 0));
}
