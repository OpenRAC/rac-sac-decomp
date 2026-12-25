/* ArenaWeight_InitType__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the four sounds of the arena weights and keeps their handles. The pointer
 * that each search returns is dropped; the handle is read from the local that it filled.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];        /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L14_003D8578;
extern SOUND_ASSET_HANDLE D_L14_003D8580;
extern SOUND_ASSET_HANDLE D_L14_003D8588;
extern SOUND_ASSET_HANDLE D_L14_003D8590;
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out,
    unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void ArenaWeight_InitType__FP8MobyType(struct MobyType *type)
{
    LoadSound(&D_L14_003D8578, 0x6DBE0EA3, 0xDDC6A67C);
    LoadSound(&D_L14_003D8580, 0x6DBE0EA3, 0xD49E038E);
    LoadSound(&D_L14_003D8588, 0x6DBE0EA3, 0x5075FF81);
    LoadSound(&D_L14_003D8590, 0x6DBE0EA3, 0x22EF3D55);
}
