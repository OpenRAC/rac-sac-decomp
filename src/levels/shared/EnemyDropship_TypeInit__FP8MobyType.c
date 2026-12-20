/* EnemyDropship_TypeInit__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the moby type pointer in a module global and looks up the dropship sounds.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUDSOUND_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern struct MobyType *D_L08_001F005C;
extern struct SOUND_ASSET_HANDLE D_L08_00321BD0;
extern const unsigned int D_L08_00224758[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void EnemyDropship_TypeInit__FP8MobyType(struct MobyType *self)
{
    D_L08_001F005C = self;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L08_00321BD0, 0xFFED969F,
        D_L08_00224758, 3);
}
