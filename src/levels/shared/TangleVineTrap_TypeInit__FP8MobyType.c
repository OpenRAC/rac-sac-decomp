/* TangleVineTrap_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the tangle vine trap sound assets for its moby type.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct MobyType;
struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE D_L01_003B0D70;
extern const unsigned int D_L01_002ADE48[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void TangleVineTrap_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_003B0D70, 0x5E70B50B,
        D_L01_002ADE48, 2);
}
