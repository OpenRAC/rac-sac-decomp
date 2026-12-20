/* HellaCarrier_InitType__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sound list for this type's asset handle.
 *
 * Adapted from sac src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern char g_hellaCarrier_soundHandles[];
extern const unsigned int D_L11_002C55F0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void HellaCarrier_InitType__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)g_hellaCarrier_soundHandles,
        0x6DBE0EA3, D_L11_002C55F0, 1);
}
