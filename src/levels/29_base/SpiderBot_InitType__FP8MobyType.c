/* SpiderBot_InitType__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1Fan_TypeInit__FP8MobyType.c.
 *
 * Registers the firecracker state for this type, then looks up its sound assets.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int state);
extern char D_L29_003C4E00[];
extern const unsigned int D_L29_002C1F18[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void SpiderBot_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L29_003C4E00,
        0x09E658AD, D_L29_002C1F18, 3);
}
