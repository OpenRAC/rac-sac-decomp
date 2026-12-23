/* A5SpotlightController_InitType__FP8MobyType -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the three sound assets of the spotlight controller type and keeps
 * their handles.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];                /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L25_003DAEE0;
extern SOUND_ASSET_HANDLE D_L25_003DAEE8;
extern SOUND_ASSET_HANDLE D_L25_003DAEF0;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out,
    unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void A5SpotlightController_InitType__FP8MobyType(struct MobyType *type)
{
    LoadSound(&D_L25_003DAEE0, 0x6DBE0EA3, 0x9A76D289);
    LoadSound(&D_L25_003DAEE8, 0x6DBE0EA3, 0x8D35F376);
    LoadSound(&D_L25_003DAEF0, 0x6DBE0EA3, 0xAF87E526);
}
