/* Lvl07BoltMakerController_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up this level's bolt maker sound assets when the moby type is initialised.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern struct SOUND_ASSET_HANDLE D_L19_003BEF80;
extern const unsigned int D_L19_002BB3A0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Lvl07BoltMakerController_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L19_003BEF80, 0x6DBE0EA3,
        D_L19_002BB3A0, 2);
}
