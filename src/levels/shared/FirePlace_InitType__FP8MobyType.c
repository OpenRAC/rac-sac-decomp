/* FirePlace_InitType__FP8MobyType -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the fire, fire base and smoke materials of the fireplace and registers
 * the particle system of its fire.
 */

struct MobyType;

extern unsigned int g_FirePlace_fireMat;
extern int D_L07_0025B1F8;
extern unsigned int g_FirePlace_fireBaseMat;
extern unsigned int g_FirePlace_smokeMat1;
extern unsigned int g_FirePlace_smokeMat2;
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void FirePlace_InitType__FP8MobyType(struct MobyType *type)
{
    g_FirePlace_fireMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, g_ParticleTextureHandles[81], 0, 0, 1, 1, 0, 3, 10, 0);
    D_L07_0025B1F8 = DUST_RegisterParticleSystem__FUi(g_FirePlace_fireMat);
    g_FirePlace_fireBaseMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, g_ParticleTextureHandles[86], 0, 0, 1, 1, 0, 3, 7, 0);
    g_FirePlace_smokeMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[284], 0, 0, 1, 0, 0, 1, 10, 0);
    g_FirePlace_smokeMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[284], 0, 0, 1, 0, 0, 3, 10, 0);
}
