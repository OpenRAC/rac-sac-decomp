/* Arena3DodgeballCannon_InitType__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the firecracker effect of the dodgeball cannon and looks up its sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];    /* 0x00 */
} SOUND_ASSET_HANDLE;

struct MobyType;

extern SOUND_ASSET_HANDLE D_L14_003D5858;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *handle, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *handle = found;
}

void Arena3DodgeballCannon_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x1E);
    LoadSound(&D_L14_003D5858, 0xBB83FFC5, 0x4450C8EF);
}
