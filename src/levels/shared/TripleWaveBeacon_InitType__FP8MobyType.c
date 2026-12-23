/* TripleWaveBeacon_InitType__FP8MobyType -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the three sound assets of the wave beacon type and keeps
 * their handles.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];                /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L03_003DACC8;
extern SOUND_ASSET_HANDLE D_L03_003DACD0;
extern SOUND_ASSET_HANDLE D_L03_003DACD8;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out,
    unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void TripleWaveBeacon_InitType__FP8MobyType(struct MobyType *type)
{
    LoadSound(&D_L03_003DACC8, 0x36919224, 0x5C0FF587);
    LoadSound(&D_L03_003DACD0, 0x36919224, 0x80AA8CDB);
    LoadSound(&D_L03_003DACD8, 0x36919224, 0x8CD3794E);
}
