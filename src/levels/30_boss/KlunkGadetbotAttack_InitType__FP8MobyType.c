/* KlunkGadetbotAttack_InitType__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1Fan_TypeInit__FP8MobyType.c.
 *
 * Registers the firecracker state for this type, then looks up its sound assets.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int state);
extern char G_kgaSoundHandle[];
extern const unsigned int D_L30_00298CD0[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void KlunkGadetbotAttack_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x02);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)G_kgaSoundHandle,
        0x6DBE0EA3, D_L30_00298CD0, 3);
}
