/* HUDSOUND_Init__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the HUD sound assets.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE D_FE_00144960;
extern const unsigned int D_FE_001449D0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void HUDSOUND_Init__Fv(void)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_FE_00144960, 0xAA2CD93E,
        D_FE_001449D0, 14);
}
