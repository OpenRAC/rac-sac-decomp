/* Lvl04EggBuilding_TypeInit__FP8MobyType -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the dust material of the egg building, registers its dust wave system and
 * looks up its two sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L10_0026E510;
extern SOUND_ASSET_HANDLE D_L10_003B2568[2];
extern const unsigned int D_L10_002AEE18[2];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int DUST_RegisterWaveSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *sounds, unsigned int bank, const unsigned int *ids, int count);

void Lvl04EggBuilding_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L10_0026E510 = DUST_RegisterWaveSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[6], 0, 1, 1, 1, 0, 1, 6, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L10_003B2568, 0x6DBE0EA3, D_L10_002AEE18, 2);
}
