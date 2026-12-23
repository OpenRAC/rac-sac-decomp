/* Wrench_InitType__FP8MobyType -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the wrench's sounds and firecracker effects, then builds the flame
 * materials and registers their particle systems.
 */

typedef struct MobyType MobyType;

struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
};

typedef struct Spitfire_EmitterConfig Spitfire_EmitterConfig;

typedef struct GENPAR_MobyFlameFireConfig {
    char pad_00[0x60];
} GENPAR_MobyFlameFireConfig;

/* Registered particle systems of one flame, a pair per effect. */
typedef struct FlameSystems {
    int first;                      /* 0x00 */
    char pad_04[0xC];
    int second;                     /* 0x10 */
} FlameSystems;

extern MobyType *g_WrenchType;
extern struct SOUND_ASSET_HANDLE D_L03_003DAE18[4];
extern struct SOUND_ASSET_HANDLE D_L03_003DAE08[2];
extern const unsigned int D_L03_002D8A68[];
extern const unsigned int D_L03_002D8A50[];
extern Spitfire_EmitterConfig g_Wrench_spitFireConfig;
extern GENPAR_MobyFlameFireConfig D_L03_002967E8;
extern GENPAR_MobyFlameFireConfig D_L03_00296870;
extern GENPAR_MobyFlameFireConfig D_L03_002968D0;
extern FlameSystems D_L03_00296848;
extern FlameSystems D_L03_00296930;
extern int g_ParticleTextureHandles[];

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void Spitfire_RefreshConfig__FP22Spitfire_EmitterConfig(Spitfire_EmitterConfig *config);
extern void GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(GENPAR_MobyFlameFireConfig *config, unsigned int material);
extern int GENPAR_MobyFlameFireRegister__FUi(unsigned int material);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

void Wrench_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;
    unsigned int material2;
    unsigned int smoke;
    unsigned int smoke2;

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DAE18, 0x36919224, D_L03_002D8A68, 4);
    g_WrenchType = type;

    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(13);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(15);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(14);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(28);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(31);
    Spitfire_RefreshConfig__FP22Spitfire_EmitterConfig(&g_Wrench_spitFireConfig);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[82], 0, 0, 0, 0, 0, 2, 10, 0);
    material2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[85], 0, 0, 0, 0, 0, 2, 10, 0);
    GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(&D_L03_002967E8, material);
    D_L03_00296848.first = GENPAR_MobyFlameFireRegister__FUi(material);
    D_L03_00296848.second = GENPAR_MobyFlameFireRegister__FUi(material2);

    smoke = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[83], 0, 0, 0, 0, 0, 3, 10, 0);
    smoke2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[84], 0, 0, 0, 0, 0, 1, 10, 0);
    GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(&D_L03_00296870, smoke);
    GENPAR_MobyFlameFireRefreshConfig__FP26GENPAR_MobyFlameFireConfigUi(&D_L03_002968D0, smoke2);
    D_L03_00296930.first = GENPAR_MobyFlameFireRegister__FUi(smoke);
    D_L03_00296930.second = GENPAR_MobyFlameFireRegister__FUi(smoke2);

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DAE08, 0x36919224, D_L03_002D8A50, 2);
}
