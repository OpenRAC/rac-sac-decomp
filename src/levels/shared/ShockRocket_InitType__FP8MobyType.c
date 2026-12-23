/* ShockRocket_InitType__FP8MobyType -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the sounds of the shock rocket launcher and registers its footprint,
 * flare and muzzle flash effects.
 */

typedef struct MobyType MobyType;
typedef struct PAR_Group PAR_Group;
typedef struct { unsigned int id[2]; } SOUND_ASSET_HANDLE;
typedef struct { char pad_00[0x20]; } DECAL_CSRampConfig;
typedef struct { char pad_00[0x10]; } DECAL_CircleVolume;
typedef struct { char pad_00[0x48]; } FLASH_EmitterConfig;
typedef struct { char pad_00[0x40]; } AttentionGetter_FlareConfig;

extern int g_ParticleTextureHandles[];
extern SOUND_ASSET_HANDLE D_L03_003DABC0;
extern SOUND_ASSET_HANDLE D_L03_003DABC8[];
extern const unsigned int D_L03_002D8410[];
extern DECAL_CSRampConfig D_L03_002965D0;
extern DECAL_CircleVolume D_L03_002965F0;
extern int D_L03_00296600;
extern int D_L03_00296604;
extern FLASH_EmitterConfig D_L03_00296608;
extern AttentionGetter_FlareConfig D_L03_003DAAA8;

extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *list, int count);
extern void electricXplo_RegisterParts__Fv(void);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(unsigned int material, DECAL_CSRampConfig *ramp, DECAL_CircleVolume *circle, void (*update)(PAR_Group *));
extern void AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(AttentionGetter_FlareConfig *config);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config);

static __inline__ void FindSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE handle;

    LOADER_FindSound__FUiUi(&handle, bank, id);
    *out = handle;
}

void ShockRocket_InitType__FP8MobyType(MobyType *type)
{
    FindSound(&D_L03_003DABC0, 0xAA2CD93E, 0x8FCE367C);
    electricXplo_RegisterParts__Fv();
    D_L03_00296600 = Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x10, g_ParticleTextureHandles[0x12B], 0, 0, 1, 1, 0, 3, 6, 0),
        &D_L03_002965D0, &D_L03_002965F0, 0);
    AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(&D_L03_003DAAA8);
    D_L03_00296604 = FLASH_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0xB, g_ParticleTextureHandles[0x59], 0, 0, 1, 1, 0, 3, 0xA, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L03_00296608);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DABC8, 0xD9B13014, D_L03_002D8410, 1);
}
