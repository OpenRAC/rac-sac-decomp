/* lvl01ForceField_InitType__FP8MobyType -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two materials of the force field.
 */

typedef struct MobyType MobyType;

extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

extern unsigned int D_L01_003B24B8;
extern unsigned int D_L01_003B24BC;

void lvl01ForceField_InitType__FP8MobyType(MobyType *type)
{
    D_L01_003B24B8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[53], 0, 0, 1, 0, 1, 3, 7, 0);
    D_L01_003B24BC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[74], 0, 0, 1, 0, 1, 3, 7, 0);
}
