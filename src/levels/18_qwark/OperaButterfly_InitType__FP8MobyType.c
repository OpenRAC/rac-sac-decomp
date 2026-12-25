/* OperaButterfly_InitType__FP8MobyType -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the type of the opera butterflies and registers the smoke and sparkle
 * systems of their explosion.
 */

typedef struct MobyType MobyType;

extern int g_ParticleTextureHandles[];
extern MobyType *D_L18_002141E0;
extern int D_L18_002141D8;
extern int D_L18_002141DC;

extern void OperaShared_Init__Fv(void);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);
extern int Sparkle_Register__FUi(unsigned int material);

void OperaButterfly_InitType__FP8MobyType(MobyType *type)
{
    D_L18_002141E0 = type;
    OperaShared_Init__Fv();
    D_L18_002141D8 = FIRESMOKE_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[99], 0, 0, 1, 1, 0, 7, 0, 0));
    D_L18_002141DC = Sparkle_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[19], 0, 0, 1, 1, 0, 3, 0, 0));
}
