/* SpaceLemon_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the space lemon type and registers the spark system of its
 * effects.
 */

struct MobyType;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern int D_L23_002BAFD4;
extern struct MobyType *D_L23_0020CB80;
extern unsigned int D_L23_0020CB84;

void SpaceLemon_InitType__FP8MobyType(struct MobyType *type)
{
    D_L23_0020CB80 = type;
    D_L23_0020CB84 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L23_002BAFD4, 0, 0, 1, 1, 0, 3, 0, 0));
}
