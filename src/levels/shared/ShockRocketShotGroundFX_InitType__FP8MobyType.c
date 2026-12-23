/* ShockRocketShotGroundFX_InitType__FP8MobyType -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the flash of the shock rocket ground effect and finds its sound.
 */

typedef struct MobyType MobyType;
typedef struct SOUND_ASSET_HANDLE {
    unsigned int id[2];
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L03_00296654;
extern SOUND_ASSET_HANDLE D_L03_003DABE0[];
extern const unsigned int D_L03_002D84F8[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *list, int count);

void ShockRocketShotGroundFX_InitType__FP8MobyType(MobyType *type)
{
    D_L03_00296654 = FLASH_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0xB, g_ParticleTextureHandles[0x59], 0, 0, 1, 1, 0, 3, 0xA, 2));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DABE0, 0xD9B13014, D_L03_002D84F8, 1);
}
