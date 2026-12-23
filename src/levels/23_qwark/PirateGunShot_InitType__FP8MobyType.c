/* PirateGunShot_InitType__FP8MobyType -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the gun shot's trail materials, registers their particle systems with
 * both sets of settings, and looks up the shot's sound.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

typedef struct GENPAR_ForceGateTrailConfig {
    char pad_00[0x20];
} GENPAR_ForceGateTrailConfig;

typedef struct GENPAR_UVColorRotConfig {
    char pad_00[0x2C];
} GENPAR_UVColorRotConfig;

extern MobyType *D_L23_0020C760;
extern int D_L23_0020C764;
extern int D_L23_0020C768;
extern GENPAR_ForceGateTrailConfig D_L23_0020C770[2];
extern GENPAR_UVColorRotConfig D_L23_0020C7B0[2];
extern int D_L23_002BB0AC;
extern SOUND_ASSET_HANDLE D_L23_00340798;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern int GENPAR_ForceGateTrailRegister__FUi(unsigned int material);
extern void GENPAR_ForceGateTrailRefreshConfig__FP27GENPAR_ForceGateTrailConfigUi(GENPAR_ForceGateTrailConfig *config, unsigned int material);
extern int GENPAR_UVColorRotRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(GENPAR_UVColorRotConfig *config, unsigned int material);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void PirateGunShot_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    D_L23_0020C760 = type;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L23_002BB0AC, 0, 0, 1, 1, 0, 3, 10, 2);
    D_L23_0020C764 = GENPAR_ForceGateTrailRegister__FUi(material);
    GENPAR_ForceGateTrailRefreshConfig__FP27GENPAR_ForceGateTrailConfigUi(&D_L23_0020C770[0], material);
    GENPAR_ForceGateTrailRefreshConfig__FP27GENPAR_ForceGateTrailConfigUi(&D_L23_0020C770[1], material);
    material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(material, 0);
    D_L23_0020C768 = GENPAR_UVColorRotRegister__FUi(material);
    GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(&D_L23_0020C7B0[0], material);
    GENPAR_UVColorRotRefreshConfig__FP23GENPAR_UVColorRotConfigUi(&D_L23_0020C7B0[1], material);
    LoadSound(&D_L23_00340798, 0x602E1EE4, 0x87C28DB4);
}
