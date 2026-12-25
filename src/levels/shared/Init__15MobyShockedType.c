/* Init__15MobyShockedType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the shock effects, the material of their arcs and the
 * streak particle system of their sparks.
 */

typedef struct MobyShockedType MobyShockedType;

extern char D_L01_003B31C8[];
extern const char D_L01_002AF330[];
extern unsigned int D_L01_0026CEEC;
extern int D_L01_0026CEF0;
extern int g_ParticleTextureHandles[];
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

void Init__15MobyShockedType(MobyShockedType *self)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L01_003B31C8, D_L01_002AF330);
    D_L01_0026CEEC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[0x11C], 0, 1, 1, 0, 1, 2, 6, 0);
    D_L01_0026CEF0 = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, g_ParticleTextureHandles[0x4C], 0, 0, 1, 1, 0, 3, 10, 0));
}
