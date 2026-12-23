/* CactusPirateBigShot_InitType__FP8MobyType -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the big pirate shot type: two particle systems, the firecracker effect
 * and the sounds.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_UVColorRotConfig GENPAR_UVColorRotConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

extern MobyType *D_L27_0020B66C;
extern int D_L27_002B9F30;
extern SOUND_ASSET_HANDLE D_L27_00340F78[2];
extern const unsigned int D_L27_00242770[2];
extern int D_L27_0020B670;
extern int D_L27_0020B674;
extern GENPAR_UVColorRotConfig D_L27_0020B678;
extern GENPAR_UVColorRotConfig D_L27_0020B6A8;

extern unsigned int DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(unsigned int material, int blend);
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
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

void CactusPirateBigShot_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    D_L27_0020B66C = type;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L27_002B9F30, 0, 0, 1, 1, 0, 1, 10, 2);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    D_L27_0020B670 = GENPAR_UVColorRotRegister__FUi(material);
    GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(&D_L27_0020B678, material);
    material = DRAW_SetMaterialBlend__FUi14DRAW_BlendMode(material, 3);
    material = DRAW_SetMaterialLayer__FUi10DRAW_Layer(material, 17);
    D_L27_0020B674 = GENPAR_UVColorRotRegister__FUi(material);
    GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(&D_L27_0020B6A8, material);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(46);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L27_00340F78, 0xEF76F84F,
                                                     D_L27_00242770, 2);
}
