/* CrateAmmoVehicle_TypeInit__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/29_base/Balcony_TypeInit__FP8MobyType.c.
 *
 * Runs the shared crate type setup, then looks up the ammo crate sound assets.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void CrateShared_DefaultTypeInit__FP8MobyType(struct MobyType *type);
extern char D_L08_00321980[];
extern const unsigned int D_L08_002243C0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void CrateAmmoVehicle_TypeInit__FP8MobyType(struct MobyType *type)
{
    CrateShared_DefaultTypeInit__FP8MobyType(type);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L08_00321980,
        0x568FE849, D_L08_002243C0, 1);
}
