/* AcidFountain_InitType__FP8MobyType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the texture of each fountain form and registers the two particle
 * systems the fountain uses.
 */

typedef struct AcidFountainFormInfo {
    unsigned int formId;            /* 0x00 */
    unsigned int textureAsset;      /* 0x04 */
    int texture;                    /* 0x08 */
    char pad_0C[0x4];
    int unk_10;                     /* 0x10 */
    char pad_14[0x30];
} AcidFountainFormInfo;

struct MobyType;

extern AcidFountainFormInfo D_L07_0025AB48[2];
extern int D_L07_0025AA80;
extern int D_L07_0025AA84;
extern int g_ParticleTextureHandles[];

extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void AcidFountain_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int i;

    for (i = 0; i < 2; i++)
        D_L07_0025AB48[i].texture = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(D_L07_0025AB48[i].textureAsset, 9);

    D_L07_0025AA80 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[291], 0, 0, 1, 1, 1, 3, 10, 0));
    D_L07_0025AA84 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            13, g_ParticleTextureHandles[88], 0, 0, 1, 1, 0, 3, 10, 0));
}
