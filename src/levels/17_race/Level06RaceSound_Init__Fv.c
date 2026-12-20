/* Level06RaceSound_Init__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the race sound assets for level 6.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE g_l06rSoundHandle;
extern const unsigned int D_L17_00231108[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Level06RaceSound_Init__Fv(void)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&g_l06rSoundHandle, 0x6DBE0EA3,
        D_L17_00231108, 28);
}
