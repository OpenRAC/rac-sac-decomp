/* ExplodingScubaTank_InitType__FP8MobyType -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1Fan_TypeInit__FP8MobyType.c.
 *
 * Registers two firecracker actors, then looks up the sound assets.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern char D_L29_003C1188[];
extern const unsigned int D_L29_002C0268[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void ExplodingScubaTank_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x27);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x2C);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L29_003C1188,
        0x6DBE0EA3, D_L29_002C0268, 1);
}
