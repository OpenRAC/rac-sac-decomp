/* ExplosiveTank_TypeInit__FP8MobyType -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the sounds of the explosive tank and registers the smoke and the two fires of
 * its explosion.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct GENPAR_CrateSmokeOuterConfig {
    char pad_00[0x44];
} GENPAR_CrateSmokeOuterConfig;

typedef struct GENPAR_FireConfig {
    char pad_00[0x40];
} GENPAR_FireConfig;

extern int g_ParticleTextureHandles[];
extern SOUND_ASSET_HANDLE D_L22_003BEE10;
extern SOUND_ASSET_HANDLE D_L22_003BEE18;
extern int D_L22_003C3E70;
extern int D_L22_003C3E74;
extern int D_L22_003C3E78;
extern GENPAR_FireConfig D_L22_0027C320;
extern GENPAR_FireConfig D_L22_0027C360;
extern GENPAR_CrateSmokeOuterConfig D_L22_0027C3A0;

extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_CrateSmokeOuterRegister__FUi(unsigned int material);
extern void GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(GENPAR_CrateSmokeOuterConfig *config, unsigned int material);
extern int GENPAR_FireRegister__FUi(unsigned int material);
extern void GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(GENPAR_FireConfig *config, unsigned int material);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ unsigned int MakeParticleMaterial(int texture)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        20, texture, 0, 0, 0, 1, 1, 3, 10, 0);

    return DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[texture]);
}

void ExplosiveTank_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int material;

    LoadSound(&D_L22_003BEE10, 0x6DBE0EA3, 0x475B2E92);
    LoadSound(&D_L22_003BEE18, 0x6DBE0EA3, 0xFBB15CB9);

    material = MakeParticleMaterial(84);
    D_L22_003C3E78 = GENPAR_CrateSmokeOuterRegister__FUi(material);
    GENPAR_CrateSmokeOuterRefreshConfig__FP28GENPAR_CrateSmokeOuterConfigUi(&D_L22_0027C3A0, material);

    material = MakeParticleMaterial(84);
    D_L22_003C3E70 = GENPAR_FireRegister__FUi(material);
    GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L22_0027C320, material);

    material = MakeParticleMaterial(84);
    D_L22_003C3E74 = GENPAR_FireRegister__FUi(material);
    GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L22_0027C360, material);
}
