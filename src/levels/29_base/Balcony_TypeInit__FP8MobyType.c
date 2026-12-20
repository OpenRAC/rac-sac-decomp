/* Balcony_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 *
 * Looks up the balcony sound assets into the handle for this moby type.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern char D_L29_003BF080[];
extern const unsigned int D_L29_002BEBA0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Balcony_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L29_003BF080,
        0x6DBE0EA3, D_L29_002BEBA0, 2);
}
