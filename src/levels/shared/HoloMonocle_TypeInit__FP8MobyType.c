/* HoloMonocle_TypeInit__FP8MobyType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the textures of the holo monocle display and looks up its sounds.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);

extern unsigned int g_holoMonocle_reticleMat;
extern int D_L01_0026C168;
extern int D_L01_0026C16C;
extern int D_L01_0026C170;
extern int D_L01_0026C174;
extern SOUND_ASSET_HANDLE D_L01_003AFEB8[6];
extern const unsigned int D_L01_002AC480[6];

void HoloMonocle_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L01_0026C174 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x3929FC54, 9);
    g_holoMonocle_reticleMat = DRAW_SetMaterialTexHandle__FUii(g_holoMonocle_reticleMat, D_L01_0026C174);
    D_L01_0026C168 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x9E069D32, 9);
    D_L01_0026C16C = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0xBBE2B2D6, 9);
    D_L01_0026C170 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x88397516, 9);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L01_003AFEB8, 0x7766B1F5, D_L01_002AC480, 6);
}
