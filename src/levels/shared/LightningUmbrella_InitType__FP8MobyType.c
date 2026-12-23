/* LightningUmbrella_InitType__FP8MobyType -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the flash and dust systems of the lightning umbrella, refreshes its
 * flash configuration and looks up its sounds.
 */

struct MobyType;
struct FLASH_EmitterConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char data[8];          /* 0x00 */
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L01_0026C460;          /* flash system */
extern int D_L01_0026C2B4;          /* dust system */
extern char D_L01_0026C468[];       /* flash configuration */
extern const unsigned int D_L01_002AC728[];
extern SOUND_ASSET_HANDLE g_lightningUmbrella_SoundHandles[4];
extern SOUND_ASSET_HANDLE D_L01_003B0788;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(struct FLASH_EmitterConfig *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void LightningUmbrella_InitType__FP8MobyType(struct MobyType *type)
{
    D_L01_0026C460 = FLASH_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[288], 0, 1, 0, 1, 1, 3, 10, 2));
    D_L01_0026C2B4 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            10, g_ParticleTextureHandles[60], 0, 0, 1, 1, 0, 1, 10, 0));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig((struct FLASH_EmitterConfig *)D_L01_0026C468);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(43);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_lightningUmbrella_SoundHandles, 0xD526AC1A,
                                                     D_L01_002AC728, 4);
    LoadSound(&D_L01_003B0788, 0xAA2CD93E, 0x8FCE367C);
}
