/* Lvl03Salad_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material of the salad debris and registers its particle system.
 */

struct MobyType;

extern int D_L07_00311EE8;
extern unsigned int D_L07_0025C044;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);

void Lvl03Salad_InitType__FP8MobyType(struct MobyType *type)
{
    D_L07_0025C044 = DEBRIS_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x13, D_L07_00311EE8, 0, 1, 1, 1, 0, 1, 10, 2));
}
