/* MidgeSpawner_TypeInit__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1Fan_TypeInit__FP8MobyType.c.
 *
 * Registers a firecracker actor, then looks up the sound assets.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern char D_L19_003BF198[];
extern const unsigned int D_L19_002BBE70[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void MidgeSpawner_TypeInit__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x30);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L19_003BF198,
        0xF29C4C65, D_L19_002BBE70, 1);
}
