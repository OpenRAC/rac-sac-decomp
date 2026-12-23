/* Level08Crate_InitType__FP8MobyType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the two sound assets of the crate type and keeps their handles.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];        /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L22_003C1F68;
extern SOUND_ASSET_HANDLE D_L22_003C1F70;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out,
    unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void Level08Crate_InitType__FP8MobyType(struct MobyType *type)
{
    LoadSound(&D_L22_003C1F68, 0x6DBE0EA3, 0x1CD23A5B);
    LoadSound(&D_L22_003C1F70, 0x6DBE0EA3, 0x06DE3D55);
}
