/* Skier_TypeInit__FP8MobyType -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all skiers share: driving values, explosion, charge effect, snow
 * and sounds.
 */

struct MobyType;
typedef struct MobyType MobyType;
typedef struct SOUND_ASSET_HANDLE { int data[2]; } SOUND_ASSET_HANDLE;
typedef struct VehicleConfig { char data[0x50]; } VehicleConfig;

extern void Vehicle_ConfigRefresh__FP13VehicleConfig(void *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zWrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int EnergyCharge_Register__FUi(unsigned int material);
extern void SnowSpray_RefreshConfig__FP15SnowSprayConfig(void *config);
extern void SnowEffects_Init__Fv(void);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern VehicleConfig D_L08_001F0440;
extern VehicleConfig D_L08_001F0490;
extern char D_L08_001F0558[];
extern int D_L08_0029C28C;
extern int D_L08_001F0438;
extern SOUND_ASSET_HANDLE D_L08_00321BF0[5];
extern const unsigned int D_L08_00224E78[5];

void Skier_TypeInit__FP8MobyType(MobyType *type)
{
    Vehicle_ConfigRefresh__FP13VehicleConfig(&D_L08_001F0440);
    Vehicle_ConfigRefresh__FP13VehicleConfig(&D_L08_001F0490);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    D_L08_001F0438 = EnergyCharge_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, D_L08_0029C28C, 0, 1, 1, 1, 0, 3, 10, 0));
    SnowSpray_RefreshConfig__FP15SnowSprayConfig(D_L08_001F0558);
    SnowEffects_Init__Fv();
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L08_00321BF0, 0xAFA6C809, D_L08_00224E78, 5);
}
