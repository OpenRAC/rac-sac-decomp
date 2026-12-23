/* ClankSnowboard_TypeInit__FP8MobyType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the snowboard's vehicle and snow effect tuning, remembers the
 * snowboard object and finds its sounds.
 */

struct Moby;
struct SOUND_ASSET_HANDLE;
struct VehicleConfig;
struct SnowSprayConfig;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
} MobyType;

extern struct VehicleConfig D_L08_001EFE80;
extern struct SnowSprayConfig D_L08_00321938;
extern struct Moby *g_cvPMoby;
extern struct SOUND_ASSET_HANDLE g_csSoundHandle;
extern const unsigned int D_L08_00224360[];

extern void Vehicle_ConfigRefresh__FP13VehicleConfig(struct VehicleConfig *config);
extern void SnowEffects_Init__Fv(void);
extern void SnowSpray_RefreshConfig__FP15SnowSprayConfig(struct SnowSprayConfig *config);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *list, int count);

void ClankSnowboard_TypeInit__FP8MobyType(MobyType *type)
{
    Vehicle_ConfigRefresh__FP13VehicleConfig(&D_L08_001EFE80);
    SnowEffects_Init__Fv();
    SnowSpray_RefreshConfig__FP15SnowSprayConfig(&D_L08_00321938);
    g_cvPMoby = type->mobys;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&g_csSoundHandle, 0x3FD638C5, D_L08_00224360, 1);
}
