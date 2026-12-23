/* Lvl08Thorns_InitType__FP8MobyType -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the thorn type and registers the particle system it draws with.
 */

typedef struct MobyType MobyType;

extern int D_L23_002BAD90;
extern MobyType *D_L23_0020C748;
extern unsigned int D_L23_0020C74C;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int PESTICIDE_RegisterParticleSystem__FUi(unsigned int material);

void Lvl08Thorns_InitType__FP8MobyType(MobyType *type)
{
    D_L23_0020C74C = PESTICIDE_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            14, D_L23_002BAD90, 0, 0, 0, 1, 0, 1, 0, 0));
    D_L23_0020C748 = type;
}
