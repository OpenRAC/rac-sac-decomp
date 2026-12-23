/* BeeMine_InitType__FP8MobyType -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sound asset of the bee mine type and keeps its handle.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];                /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L03_003D8890;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out,
    unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void BeeMine_InitType__FP8MobyType(struct MobyType *type)
{
    LoadSound(&D_L03_003D8890, 0xAA2CD93E, 0x8FCE367C);
}
