/* Arena3SentryTurret_InitType__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a module flag byte and looks up the sentry turret sounds.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUDSOUND_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;

extern unsigned char D_L14_00294A08;
extern struct SOUND_ASSET_HANDLE D_L14_003D5880;
extern const unsigned int D_L14_002D4020[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Arena3SentryTurret_InitType__FP8MobyType(void *self)
{
    D_L14_00294A08 = 0;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L14_003D5880, 0xEC4D79D0,
        D_L14_002D4020, 5);
}
