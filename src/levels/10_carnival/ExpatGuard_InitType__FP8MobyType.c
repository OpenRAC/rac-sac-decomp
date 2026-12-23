/* ExpatGuard_InitType__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the guard type: its firecracker, the setup shared by all expats and
 * three particle materials.
 */

typedef struct MobyType MobyType;

extern unsigned int D_L10_003B58B4;
extern unsigned int D_L10_003B58B8;
extern unsigned int D_L10_003B58BC;
extern int g_ParticleTextureHandles[];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void ExpatShared_TypeInit__FP8MobyType(MobyType *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);

void ExpatGuard_InitType__FP8MobyType(MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(21);
    ExpatShared_TypeInit__FP8MobyType(type);
    D_L10_003B58B4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        29, g_ParticleTextureHandles[307], 1, 0, 1, 1, 0, 1, 10, 2);
    D_L10_003B58BC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        30, g_ParticleTextureHandles[303], 0, 0, 1, 1, 0, 1, 10, 2);
    D_L10_003B58B8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        30, g_ParticleTextureHandles[225], 0, 0, 1, 1, 0, 1, 10, 2);
}
