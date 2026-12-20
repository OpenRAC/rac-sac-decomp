/* MidgeAlarm_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the midge alarm's sound assets into its sound handle.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE D_L19_003BF190;
extern const unsigned int D_L19_002BBE48[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void MidgeAlarm_TypeInit__FP8MobyType(void *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L19_003BF190, 0x6DBE0EA3,
        D_L19_002BBE48, 1);
}
