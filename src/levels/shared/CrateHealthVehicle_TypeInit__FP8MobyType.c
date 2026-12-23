/* CrateHealthVehicle_TypeInit__FP8MobyType -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the sound of the vehicle health crate and runs the common crate setup.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern const unsigned int D_L08_002244B0[1];
extern SOUND_ASSET_HANDLE D_L08_00321988[1];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out,
    unsigned int bank, const unsigned int *ids, int count);
extern void CrateShared_DefaultTypeInit__FP8MobyType(struct MobyType *type);

void CrateHealthVehicle_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L08_00321988, 0x189A6DE7, D_L08_002244B0, 1);
    CrateShared_DefaultTypeInit__FP8MobyType(type);
}
