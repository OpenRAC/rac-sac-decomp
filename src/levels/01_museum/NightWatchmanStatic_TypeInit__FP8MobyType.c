/* NightWatchmanStatic_TypeInit__FP8MobyType -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the spotlight, the laser bolts and the sounds of the standing
 * night watchmen.
 */

struct LASERBOLT_Config;
struct LASERBOLT_Troupe;
struct Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;         /* 0x0C */
} MobyType;

extern SOUND_ASSET_HANDLE g_nwsAlarmSoundAsset;
extern SOUND_ASSET_HANDLE D_L01_003B09D0;
extern struct LASERBOLT_Config D_L01_003B09D8;
extern struct LASERBOLT_Troupe D_L01_003B25E8;
extern const unsigned int D_L01_002AD748[];
extern void Spotlight_Init__Fv(void);
extern void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(struct LASERBOLT_Config *config);
extern void LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
    struct LASERBOLT_Troupe *troupe, unsigned int type, unsigned int id,
    const struct LASERBOLT_Config *config, struct Moby *owner, const void *audio);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
                                                             const unsigned int *ids, int count);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void NightWatchmanStatic_TypeInit__FP8MobyType(MobyType *type)
{
    Spotlight_Init__Fv();
    LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(&D_L01_003B09D8);
    LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
        &D_L01_003B25E8, 0x84B7A676, 0xA5ECBCBA, &D_L01_003B09D8, type->mobys, 0);
    LoadSound(&g_nwsAlarmSoundAsset, 0x6DBE0EA3, 0x9AFED43D);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_003B09D0, 0x0E154F91, D_L01_002AD748, 1);
}
