/* Lvl05CardGameController_TypeInit__FP8MobyType -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads what the card game controllers share: the laser bolts, the materials of the
 * diagrams and the sounds. The last two materials are requested with the same settings and
 * kept in separate globals.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;        /* 0x0C */
} MobyType;

typedef struct LASERBOLT_Config LASERBOLT_Config;
typedef struct LASERBOLT_Troupe LASERBOLT_Troupe;
typedef struct AudioEventParams AudioEventParams;

extern int g_ParticleTextureHandles[];
extern char D_L15_0039B100[];
extern char D_L15_0039C2F0[];
extern unsigned int D_L15_0039C2E0;
extern unsigned int D_L15_0039C2E4;
extern unsigned int D_L15_0039C2E8;
extern unsigned int D_L15_0039C2EC;
extern SOUND_ASSET_HANDLE D_L15_0039B0C0[8];
extern const unsigned int D_L15_00298B40[8];

extern void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(LASERBOLT_Config *config);
extern void LASERBOLT_TroupeCreate__FP16LASERBOLT_Troupe17WEAPSTAT_DamageIDPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
    LASERBOLT_Troupe *troupe, int damage, const LASERBOLT_Config *config, Moby *moby, const AudioEventParams *audio);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *sounds, unsigned int bank,
    const unsigned int *ids, int count);

void Lvl05CardGameController_TypeInit__FP8MobyType(MobyType *type)
{
    LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config((LASERBOLT_Config *)D_L15_0039B100);
    LASERBOLT_TroupeCreate__FP16LASERBOLT_Troupe17WEAPSTAT_DamageIDPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
        (LASERBOLT_Troupe *)D_L15_0039C2F0, 0, (LASERBOLT_Config *)D_L15_0039B100, type->mobys, 0);
    D_L15_0039C2E0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        13, g_ParticleTextureHandles[309], 0, 0, 0, 1, 0, 3, 7, 0);
    D_L15_0039C2E4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        13, g_ParticleTextureHandles[309], 0, 0, 0, 1, 0, 4, 7, 0);
    D_L15_0039C2E8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[318], 1, 0, 0, 1, 1, 1, 7, 0);
    D_L15_0039C2EC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[318], 1, 0, 0, 1, 1, 1, 7, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L15_0039B0C0, 0x6DBE0EA3, D_L15_00298B40, 8);
}
