/* Level06Support_InitType__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the level 16 sound assets.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE D_L16_003BCA88;
extern const unsigned int D_L16_002B9860[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Level06Support_InitType__FP8MobyType(void *moby)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L16_003BCA88, 0x6DBE0EA3,
        D_L16_002B9860, 1);
}
