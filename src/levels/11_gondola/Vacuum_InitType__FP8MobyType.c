/* Vacuum_InitType__FP8MobyType -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the cannon vortex actor and a firecracker effect, then looks up
 * its sound assets.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1Fan_TypeInit__FP8MobyType.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern void SuckCannonVortex_Register__Fv(void);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int);
extern char D_L11_003CAFB8[];
extern const unsigned int D_L11_002C7880[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Vacuum_InitType__FP8MobyType(struct MobyType *type)
{
    SuckCannonVortex_Register__Fv();
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x1E);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L11_003CAFB8,
        0x6DBE0EA3, D_L11_002C7880, 4);
}
