/* ExpatShared_TypeInit__FP8MobyType -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all expats share: the configuration and the pool of their laser bolts
 * and the sound of their explosion. One level keeps its sounds in a bank of its own.
 */

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct LASERBOLT_Config {
    char pad_00[0x4C];
    unsigned int soundBank;         /* 0x4C */
} LASERBOLT_Config;

struct LASERBOLT_Troupe;
struct AudioEventParams;

extern int G_levelId;
extern LASERBOLT_Config D_L10_003B4D18;
extern struct LASERBOLT_Troupe D_L10_003B6ED0;
extern const struct AudioEventParams D_L10_002B0B98;
extern SOUND_ASSET_HANDLE D_L10_003B4DC8;
extern const unsigned int D_L10_002B0C48[];

extern void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(LASERBOLT_Config *config);
extern void LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
    struct LASERBOLT_Troupe *troupe, unsigned int id, unsigned int sound, const LASERBOLT_Config *config,
    Moby *owner, const struct AudioEventParams *audio);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
    const unsigned int *ids, int count);

void ExpatShared_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int bank;

    if (G_levelId == 29) {
        D_L10_003B4D18.soundBank = bank = 0x59E3B0B2;
    } else {
        D_L10_003B4D18.soundBank = bank = 0xFD27C2EC;
    }
    LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(&D_L10_003B4D18);
    LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
        &D_L10_003B6ED0, 0x625B59F3, 0x224935F4, &D_L10_003B4D18, type->mobys, &D_L10_002B0B98);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L10_003B4DC8, bank, D_L10_002B0C48, 1);
}
