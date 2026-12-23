/* Level05Elevator_InitType__FP8MobyType -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sound asset of the casino elevator type and keeps its handle.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];                /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE G_level05Elevator_soundAsset;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out,
    unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void Level05Elevator_InitType__FP8MobyType(struct MobyType *type)
{
    LoadSound(&G_level05Elevator_soundAsset, 0x6DBE0EA3, 0x1C9E480E);
}
