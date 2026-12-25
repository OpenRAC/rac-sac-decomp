/* FinalBossFightController_TypeInit__FP8MobyType -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the sounds of the fight and lists the crates of both crate types.
 */

struct SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys; /* 0x3C */
} MobyType;

extern struct SOUND_ASSET_HANDLE G_finalBossFightSoundHandle;
extern const unsigned int D_L30_00298588[];
extern Moby *D_L30_0039F6B8[];

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank,
    const unsigned int *ids, int count);
extern MobyType *MOBY_GetType__FUi(unsigned int id);

void FinalBossFightController_TypeInit__FP8MobyType(MobyType *type)
{
    MobyType *crateType;
    int count;
    int i;

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&G_finalBossFightSoundHandle, 0x6DBE0EA3, D_L30_00298588, 2);
    count = 0;
    crateType = MOBY_GetType__FUi(0x4A5B389E);
    for (; count < crateType->numMobys; count++) {
        D_L30_0039F6B8[count] = &crateType->mobys[count];
    }
    crateType = MOBY_GetType__FUi(0x78F48A6C);
    for (i = 0; i < crateType->numMobys; i++) {
        D_L30_0039F6B8[count + i] = &crateType->mobys[i];
    }
}
