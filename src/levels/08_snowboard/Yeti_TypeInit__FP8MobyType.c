/* Yeti_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the yeti sound assets.
 */

/* Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c. */

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE G_YetiSoundHandle;
extern const unsigned int D_L08_00225D10[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Yeti_TypeInit__FP8MobyType(void *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&G_YetiSoundHandle, 0x30C7B17B,
        D_L08_00225D10, 1);
}
