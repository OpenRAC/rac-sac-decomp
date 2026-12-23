/* CactusPirateShot_InitType__FP8MobyType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the pirate shot type: the trail and glow particle systems, the
 * firecracker effect and the sounds.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_UVColorRotConfig GENPAR_UVColorRotConfig;
typedef struct GENPAR_ForceGateTrailConfig GENPAR_ForceGateTrailConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

extern MobyType *D_L27_0020B6D4;
extern int D_L27_002B9F30;
extern SOUND_ASSET_HANDLE D_L27_00340F88[2];
extern const unsigned int D_L27_00242778[2];
extern int D_L27_0020B6D8;
extern int D_L27_0020B6DC;
extern GENPAR_ForceGateTrailConfig D_L27_0020B6E0;
extern GENPAR_UVColorRotConfig D_L27_0020B700;

extern int GENPAR_ForceGateTrailRegister__FUi(unsigned int material);
extern void GENPAR_ForceGateTrailRefreshConfig__FP27GENPAR_ForceGateTrailConfigUi(
    GENPAR_ForceGateTrailConfig *config, unsigned int material);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zWrite, int colorKey, int alphaKey, int wrap,
    int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern int GENPAR_UVColorRotRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(
    GENPAR_UVColorRotConfig *config, unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void CactusPirateShot_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    D_L27_0020B6D4 = type;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L27_002B9F30, 0, 0, 1, 1, 0, 2, 10, 2);
    D_L27_0020B6D8 = GENPAR_ForceGateTrailRegister__FUi(material);
    GENPAR_ForceGateTrailRefreshConfig__FP27GENPAR_ForceGateTrailConfigUi(&D_L27_0020B6E0,
                                                                          material);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    D_L27_0020B6DC = GENPAR_UVColorRotRegister__FUi(material);
    GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(&D_L27_0020B700, material);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(10);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L27_00340F88, 0xEF76F84F,
                                                     D_L27_00242778, 2);
}
