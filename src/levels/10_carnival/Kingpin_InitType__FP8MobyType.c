/* Kingpin_InitType__FP8MobyType -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the spotlights, loads the two textures of the kingpin and builds the
 * three materials of the mark that is drawn above his head.
 */

struct MobyType;

typedef struct TextureHandle {
    int id;                         /* 0x00 */
} TextureHandle;

typedef struct Material {
    unsigned int id;                /* 0x00 */
} Material;

extern TextureHandle D_L10_0026E0C8;
extern TextureHandle D_L10_0026E0CC;
extern Material D_L10_003B5ACC;
extern Material D_L10_003B5AD0;
extern Material D_L10_003B5AD4;
extern int g_ParticleTextureHandles[];

extern void Spotlight_Init__Fv(void);
extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);

void Kingpin_InitType__FP8MobyType(struct MobyType *type)
{
    Spotlight_Init__Fv();
    D_L10_0026E0C8.id = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0xBBE2B2D6, 9);
    D_L10_0026E0CC.id = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x7C7016DE, 9);
    D_L10_003B5ACC.id = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        29, g_ParticleTextureHandles[307], 1, 0, 1, 1, 0, 1, 10, 2);
    D_L10_003B5AD4.id = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        30, g_ParticleTextureHandles[303], 0, 0, 1, 1, 0, 1, 10, 2);
    D_L10_003B5AD0.id = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        30, g_ParticleTextureHandles[225], 0, 0, 1, 1, 0, 1, 10, 2);
}
