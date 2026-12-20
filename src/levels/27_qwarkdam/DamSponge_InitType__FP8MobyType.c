/* DamSponge_InitType__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the moby type pointer in a module global and looks up the sponge sounds.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUDSOUND_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern struct MobyType *D_L27_0020BAA8;
extern struct SOUND_ASSET_HANDLE D_L27_00341030;
extern const unsigned int D_L27_00242A58[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void DamSponge_InitType__FP8MobyType(struct MobyType *self)
{
    D_L27_0020BAA8 = self;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L27_00341030, 0x6DBE0EA3,
        D_L27_00242A58, 9);
}
