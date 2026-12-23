/* KlunkKingpin_TypeInit__FP8MobyType -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares everything the Kingpin Klunk needs: the materials and particle systems of his cane,
 * the memory for particles and drawing, and his sounds.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_KingpinCaneFireConfig GENPAR_KingpinCaneFireConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct DragConfig {
    char pad_00[0xC];
    float drag;                             /* 0x0C */
    float decay;                            /* 0x10 */
    char pad_14[4];
} DragConfig;

extern DragConfig D_L30_0025D9C0;
extern int D_L30_003131E8;
extern GENPAR_KingpinCaneFireConfig D_L30_0025D9D8;
extern GENPAR_KingpinCaneFireConfig D_L30_0025DA18;
extern int D_L30_0025D9B8;
extern SOUND_ASSET_HANDLE G_kkSoundHandle[4];
extern const unsigned int D_L30_00298CF8[4];

extern float expf(float x);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void GENPAR_KingpinCaneFireRefreshConfig__FP28GENPAR_KingpinCaneFireConfigUi(GENPAR_KingpinCaneFireConfig *config,
    unsigned int material);
extern int GENPAR_KingpinCaneFireRegister__FUi(unsigned int material);
extern void SuckCannonVortex_Register__Fv(void);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void PAR_ReserveMemory__Fi(int size);
extern void DRAW_ReserveMemory__FUiUiUi(unsigned int a, unsigned int b, unsigned int c);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
    const unsigned int *ids, int count);

static __inline__ void RefreshDecay(DragConfig *config)
{
    config->decay = expf(-config->drag);
}

void KlunkKingpin_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int material;

    RefreshDecay(&D_L30_0025D9C0);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        19, D_L30_003131E8, 0, 1, 1, 1, 0, 2, 10, 0);
    GENPAR_KingpinCaneFireRefreshConfig__FP28GENPAR_KingpinCaneFireConfigUi(&D_L30_0025D9D8, material);
    GENPAR_KingpinCaneFireRefreshConfig__FP28GENPAR_KingpinCaneFireConfigUi(&D_L30_0025DA18, material);
    D_L30_0025D9B8 = GENPAR_KingpinCaneFireRegister__FUi(material);
    SuckCannonVortex_Register__Fv();
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(30);
    PAR_ReserveMemory__Fi(0x80000);
    DRAW_ReserveMemory__FUiUiUi(0, 0x80000, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(G_kkSoundHandle, 0x6DBE0EA3, D_L30_00298CF8, 4);
}
