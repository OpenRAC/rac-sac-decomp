/* Lvl07CrystalMound_TypeInit__FP8MobyType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the shrapnel config, initialises the shrapnel group for the
 * moby type's form, and looks up the crystal mound sound assets.
 */

struct MobyType;
struct SOUND_ASSET_HANDLE;

typedef struct {
    char pad_00[4];
    const void *f_04;      /* 0x04 */
} TypeArg;

extern char D_L19_002786B0[];
extern char D_L19_003C0E90[];
extern struct SOUND_ASSET_HANDLE D_L19_003BEFD0;
extern const unsigned int D_L19_002BB600[];

extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *cfg);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
    void *group, const void *form, void *cfg);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Lvl07CrystalMound_TypeInit__FP8MobyType(TypeArg *self)
{
    char *cfg = D_L19_002786B0;

    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(cfg);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
        D_L19_003C0E90, self->f_04, cfg);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L19_003BEFD0, 0x6DBE0EA3,
        D_L19_002BB600, 1);
}
