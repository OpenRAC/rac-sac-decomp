/* Nefarious_TypeInit__FP8MobyType -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what every Nefarious shares: the laser bolts, the sounds and the
 * two line particle systems.
 */

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;  /* 0x0C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int value;
} SOUND_ASSET_HANDLE;

typedef struct LASERBOLT_Config LASERBOLT_Config;
typedef struct LASERBOLT_Troupe LASERBOLT_Troupe;
typedef struct AudioEventParams AudioEventParams;
typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;
typedef int (*PAR_UpdateFunc)(void *, int, const PAR_Group *, const PAR_UpdateAndTesselateContext *);

extern LASERBOLT_Config D_L30_0039E508;
extern LASERBOLT_Troupe D_L30_0039FF08;
extern SOUND_ASSET_HANDLE g_nfSoundHandle[];
extern const unsigned int D_L30_002995B0[];
extern int g_ParticleTextureHandles[];
extern int D_L30_0025DE84;
extern int D_L30_0025DE88;

extern void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(LASERBOLT_Config *config);
extern void LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
    LASERBOLT_Troupe *troupe, unsigned int id, unsigned int bank, const LASERBOLT_Config *config, Moby *moby,
    const AudioEventParams *audio);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
                                                             const unsigned int *ids, int count);
extern int Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *particles, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zWrite, int colorKey, int bloom, int blend, PAR_UpdateFunc update);

void Nefarious_TypeInit__FP8MobyType(MobyType *type)
{
    LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(&D_L30_0039E508);
    LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
        &D_L30_0039FF08, 0xA4F747A7, 0x985C7186, &D_L30_0039E508, type->mobys, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_nfSoundHandle, 0x985C7186, D_L30_002995B0, 4);
    D_L30_0025DE84 =
        Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
            9, g_ParticleTextureHandles[7], 0, 1, 0, 3,
            Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L30_0025DE88 =
        Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
            9, g_ParticleTextureHandles[7], 0, 1, 0, 3,
            Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
}
