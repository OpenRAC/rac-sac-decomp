/* Lvl04TrashCan_InitType__FP8MobyType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the trash can's sound, forgets the last can that was hit and prepares the
 * shrapnel the can breaks into.
 */

struct SOUND_ASSET_HANDLE;
struct LWSHRAPNEL_Config;
struct LWSHRAPNEL_Group;
struct MobyForm;
struct Moby;

typedef struct MobyType {
    char pad_00[0x4];
    struct MobyForm *forms; /* 0x04 */
} MobyType;

extern struct SOUND_ASSET_HANDLE D_L10_003B2DA8;
extern const unsigned int D_L10_002AEF78[];
extern struct Moby *D_L10_0026E69C;
extern struct LWSHRAPNEL_Config D_L10_0026E6A0;
extern struct LWSHRAPNEL_Group D_L10_003B61B0;

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(struct LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(struct LWSHRAPNEL_Group *group, const struct MobyForm *form, const struct LWSHRAPNEL_Config *config);

void Lvl04TrashCan_InitType__FP8MobyType(MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L10_003B2DA8, 0x6DBE0EA3, D_L10_002AEF78, 1);
    D_L10_0026E69C = 0;
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L10_0026E6A0);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(&D_L10_003B61B0, type->forms, &D_L10_0026E6A0);
}
