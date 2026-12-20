/* GlobalSound_Init__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the global sound assets.
 */

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE g_globalSoundHandle;
extern const unsigned int D_L01_002945D0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void GlobalSound_Init__Fv(void)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&g_globalSoundHandle, 0xAA2CD93E,
        D_L01_002945D0, 9);
}
