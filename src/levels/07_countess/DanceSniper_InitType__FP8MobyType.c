/* DanceSniper_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the laser sight and the firecracker of the snipers.
 */

struct MobyType;

extern int D_L07_00311EB0;
extern int D_L07_0025B158;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DustyLaser_Register__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void DanceSniper_InitType__FP8MobyType(struct MobyType *type)
{
    D_L07_0025B158 = DustyLaser_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L07_00311EB0, 0, 0, 1, 1, 0, 3, 0, 0));
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
}
