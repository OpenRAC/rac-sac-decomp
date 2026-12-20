/* Kitten_InitType__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the kitten sound assets for the moby type.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern struct SOUND_ASSET_HANDLE D_L31_00387F30;
extern const unsigned int D_L31_00285AB0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Kitten_InitType__FP8MobyType(struct MobyType *self)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L31_00387F30, 0x08F90122,
        D_L31_00285AB0, 1);
}
