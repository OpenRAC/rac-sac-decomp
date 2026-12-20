/* Sharkaplatform_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sound assets for the shark platform type.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern struct SOUND_ASSET_HANDLE D_L29_003C4DE8;
extern const unsigned int D_L29_002C1DA0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Sharkaplatform_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L29_003C4DE8, 0xBE5C351D,
        D_L29_002C1DA0, 3);
}
