/* func_L01_039918 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the blast material, registers its particle system and resets the
 * blasts.
 */

extern int D_L01_00325580;
extern int D_L01_0031B5F0;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend,
    int vertFormat, int primType);
extern int BLAST_RegisterSystem__FUi(unsigned int material);
extern void func_L01_0398E8(void);

void func_L01_039918(void)
{
    D_L01_0031B5F0 = BLAST_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, D_L01_00325580, 0, 0, 0, 1, 0, 1, 0, 0));
    func_L01_0398E8();
}
