/* PiggyNormal_TypeInit__FP8MobyType -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1Fan_TypeInit__FP8MobyType.c.
 *
 * Registers the kaboom and firecracker actors, then looks up the sound assets.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void KABOOM_Register__F22KABOOM_SortedBuiltinID(int id);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern char D_L03_003DA718[];
extern const unsigned int D_L03_002D7970[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void PiggyNormal_TypeInit__FP8MobyType(struct MobyType *type)
{
    KABOOM_Register__F22KABOOM_SortedBuiltinID(3);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L03_003DA718,
        0xCB4209CA, D_L03_002D7970, 1);
}
