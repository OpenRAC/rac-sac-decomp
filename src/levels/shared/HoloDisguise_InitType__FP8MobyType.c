/* HoloDisguise_InitType__FP8MobyType -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the textures, sounds and materials of the holo disguise and registers its
 * confetti and ring particle systems.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct FLASH_EmitterConfig {
    char pad_00[0x48];
} FLASH_EmitterConfig;

typedef struct Confetti_EmitterConfig Confetti_EmitterConfig;

extern unsigned int g_holoDisguise_scanline;
extern unsigned int g_holoDisguise_groundLight;
extern int g_ParticleTextureHandlesInternal[];
extern int g_ParticleTextureHandles[];
extern int D_L01_0026BB80;
extern FLASH_EmitterConfig D_L01_0026BB88[5];
extern int D_L01_0026BCF0;
extern int D_L01_0026BCF4;
extern Confetti_EmitterConfig D_L01_0026BCF8;
extern SOUND_ASSET_HANDLE D_L01_003ACE88[1];
extern const unsigned int D_L01_002AC2B8[1];

extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void Confetti_RefreshConfig__FP22Confetti_EmitterConfig(Confetti_EmitterConfig *config);
extern int Confetti_Register__FUi(unsigned int material);
extern void HUDHOLOMONOCLEBATTERY_SetBarColor__FUiUi(unsigned int low, unsigned int high);
extern int FLASH_OrientedRegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config);

void HoloDisguise_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;
    unsigned int i;

    D_L01_0026BB80 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x43A33E90, 9);
    g_holoDisguise_scanline = DRAW_SetMaterialTexHandle__FUii(g_holoDisguise_scanline, g_ParticleTextureHandlesInternal[269]);
    g_holoDisguise_groundLight = DRAW_SetMaterialTexHandle__FUii(g_holoDisguise_groundLight, g_ParticleTextureHandlesInternal[107]);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L01_003ACE88, 0x7766B1F5, D_L01_002AC2B8, 1);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[45], 0, 1, 1, 1, 1, 2, 6, 0);
    Confetti_RefreshConfig__FP22Confetti_EmitterConfig(&D_L01_0026BCF8);
    D_L01_0026BCF4 = Confetti_Register__FUi(material);
    HUDHOLOMONOCLEBATTERY_SetBarColor__FUiUi(0xFFFFFF66, 0xFFFFFFFF);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[263], 0, 0, 1, 1, 1, 1, 6, 0);
    D_L01_0026BCF0 = FLASH_OrientedRegisterSystem__FUi(material);
    for (i = 0; i < 5; i++) {
        FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L01_0026BB88[i]);
    }
}
