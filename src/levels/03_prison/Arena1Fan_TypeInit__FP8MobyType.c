/* Arena1Fan_TypeInit__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/29_base/Balcony_TypeInit__FP8MobyType.c.
 *
 * Registers the cannon vortex actor, then looks up its sound assets.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void SuckCannonVortex_Register__Fv(void);
extern char D_L03_003D5B00[];
extern const unsigned int D_L03_002D40D8[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Arena1Fan_TypeInit__FP8MobyType(struct MobyType *type)
{
    SuckCannonVortex_Register__Fv();
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L03_003D5B00,
        0x6DBE0EA3, D_L03_002D40D8, 4);
}
