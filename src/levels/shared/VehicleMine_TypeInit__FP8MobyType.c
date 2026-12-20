/* VehicleMine_TypeInit__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the firecracker actor, then, only on level 8, looks up the
 * vehicle mine sound assets.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HenchbotShared_TypeInit__FP8MobyType.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern int G_levelId;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern char D_L08_00321C48[];
extern const unsigned int D_L08_00225090[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void VehicleMine_TypeInit__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    if (G_levelId == 8) {
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L08_00321C48,
            0x29E37190, D_L08_00225090, 2);
    }
}
