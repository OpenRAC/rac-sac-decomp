/* ThrowTieTether_InitType__FP8MobyType -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the line, flash and spark effects of the throwing tie tethers, finds their
 * sound and records the range of tether objects of the level.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *instances;                /* 0x0C */
    char pad_10[0x2C];
    int instanceCount;              /* 0x3C */
} MobyType;

struct SOUND_ASSET_HANDLE;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef void (*TesselateFunc)(void *particles, int count, const struct PAR_Group *group,
                              const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern int D_L01_0026CB38;              /* first line system */
extern int D_L01_0026CB3C;              /* second line system */
extern int D_L01_0026CB34;              /* flash system */
extern char g_throwTieTether_flashConfig[];
extern unsigned int D_L01_003B0E38[2];  /* card materials */
extern int D_L01_002AE4E0[2];           /* card texture numbers */
extern struct SOUND_ASSET_HANDLE D_L01_003B0E40;
extern const unsigned int D_L01_002AE520[];
typedef struct MobyPointer {
    Moby *moby;
} MobyPointer;

extern MobyPointer g_pFirstTether;
extern MobyPointer g_pLastTether;

extern void Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *particles, int count, const struct PAR_Group *group,
    const struct PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, TesselateFunc tesselate);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(char *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles,
                                                             unsigned int id,
                                                             const unsigned int *list, int count);

void ThrowTieTether_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    D_L01_0026CB38 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        11, g_ParticleTextureHandles[7], 0, 0, 1, 1,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L01_0026CB3C = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        11, g_ParticleTextureHandles[81], 0, 0, 1, 1,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L01_0026CB34 = FLASH_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[27], 0, 1, 0, 1, 1, 3, 10, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(g_throwTieTether_flashConfig);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(31);
    for (i = 0; i < 2; i++) {
        D_L01_003B0E38[i] = DRAW_SetMaterialTexHandle__FUii(
            D_L01_003B0E38[i], g_ParticleTextureHandles[D_L01_002AE4E0[i]]);
    }
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_003B0E40, 0x422D8F0B, D_L01_002AE520, 1);
    g_pFirstTether.moby = type->instances;
    g_pLastTether.moby = type->instances + type->instanceCount;
}
