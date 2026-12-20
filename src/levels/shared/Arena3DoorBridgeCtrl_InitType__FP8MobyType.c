/* Arena3DoorBridgeCtrl_InitType__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sound assets used by the arena door bridge type.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE D_L14_003D5860;
extern const unsigned int D_L14_002D3F40[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Arena3DoorBridgeCtrl_InitType__FP8MobyType(void *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L14_003D5860, 0x6DBE0EA3,
        D_L14_002D3F40, 2);
}
