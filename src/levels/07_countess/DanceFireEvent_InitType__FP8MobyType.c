/* DanceFireEvent_InitType__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the spark material of the dance fire event and registers its
 * particle system.
 */

struct MobyType;

extern int D_L07_00311E38;
extern int D_L07_0025B0B8;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int primType);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);

void DanceFireEvent_InitType__FP8MobyType(struct MobyType *type)
{
    D_L07_0025B0B8 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, D_L07_00311E38, 0, 0, 1, 1, 0, 2, 0, 0));
}
