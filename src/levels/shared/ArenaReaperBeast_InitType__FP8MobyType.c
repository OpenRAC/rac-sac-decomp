/* ArenaReaperBeast_InitType__FP8MobyType -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems of the reaper beast and finds its footstep and
 * voice sounds.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FootstepSounds {
    char pad_00[0x240];
} FootstepSounds;

extern int g_ParticleTextureHandles[];
extern int D_L03_00294F78;
extern int D_L03_00294FC8;
extern int D_L03_00294FCC;
extern FootstepSounds D_L03_003D6EF0[3];
extern SOUND_ASSET_HANDLE D_L03_003D75B0[2];
extern const unsigned int D_L03_002D54E8[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *sounds, unsigned int bank, unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

#define SET_MATERIAL DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

void ArenaReaperBeast_InitType__FP8MobyType(MobyType *type)
{
    D_L03_00294F78 = STREAK_RegisterParticleSystem__FUi(
        SET_MATERIAL(11, g_ParticleTextureHandles[0x120], 0, 0, 1, 0, 1, 3, 5, 0));
    D_L03_00294FC8 = DUST_RegisterParticleSystem__FUi(
        SET_MATERIAL(22, g_ParticleTextureHandles[0x12C], 0, 0, 1, 0, 0, 1, 5, 0));
    D_L03_00294FCC = DUST_RegisterParticleSystem__FUi(
        SET_MATERIAL(23, g_ParticleTextureHandles[0x12D], 0, 0, 1, 0, 0, 3, 5, 0));
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D6EF0[0], 0x6DBE0EA3, 0xF2CFE68F);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D6EF0[1], 0x6DBE0EA3, 0xF2CFE68F);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D6EF0[2], 0x6DBE0EA3, 0x93DC5219);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D75B0, 0xA88AD241, D_L03_002D54E8, 2);
}
