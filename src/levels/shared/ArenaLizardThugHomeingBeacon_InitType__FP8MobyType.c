/* ArenaLizardThugHomeingBeacon_InitType__FP8MobyType -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the flashes, the firecracker and the laser of the homing beacon
 * and finds its three sounds.
 */

typedef struct FLASH_EmitterConfig FLASH_EmitterConfig;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct MobyType MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L03_00294BC0;
extern int D_L03_00294BC4;
extern FLASH_EmitterConfig D_L03_00294BC8;
extern FLASH_EmitterConfig D_L03_00294C10;
extern int D_L03_00294C58;
extern SOUND_ASSET_HANDLE D_L03_003D6600;
extern const unsigned int D_L03_002D4D50[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int DustyLaser_Register__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void ArenaLizardThugHomeingBeacon_InitType__FP8MobyType(MobyType *type)
{
    D_L03_00294BC0 = FLASH_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[187], 0, 0, 1, 1, 1, 3, 10, 2));
    D_L03_00294BC4 = FLASH_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[263], 0, 0, 1, 1, 1, 3, 10, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L03_00294BC8);
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L03_00294C10);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    D_L03_00294C58 = DustyLaser_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[36], 0, 0, 1, 1, 0, 3, 0, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L03_003D6600, 0xCA00C51D, D_L03_002D4D50, 3);
}
