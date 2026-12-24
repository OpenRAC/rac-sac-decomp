/* Lvl01Timing06_InitType__FP8MobyType -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the confetti particle system of the section with its own material.
 */

struct MobyType;

extern int D_L02_002C1BCC;
extern int D_L02_00348A20;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int Confetti_Register__FUi(unsigned int material);

void Lvl01Timing06_InitType__FP8MobyType(struct MobyType *type)
{
    D_L02_00348A20 = Confetti_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, D_L02_002C1BCC, 0, 1, 0, 1, 0, 1, 6, 0));
}
