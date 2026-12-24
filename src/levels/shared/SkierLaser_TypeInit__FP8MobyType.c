/* SkierLaser_TypeInit__FP8MobyType -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the firecracker of the laser's hits, makes the material its bolts
 * are drawn with and lets the help text about it be shown again.
 */

struct MobyType;

extern int D_L08_0029C3A0;
extern unsigned int D_L08_00322480;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

void SkierLaser_TypeInit__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(2);
    D_L08_00322480 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, D_L08_0029C3A0, 0, 0, 0, 1, 0, 2, 6, 0);
    HUDHELP_ForgetHelpWasShown__Fi(-0x181);
}
