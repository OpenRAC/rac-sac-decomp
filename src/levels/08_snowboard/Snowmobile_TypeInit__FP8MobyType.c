/* Snowmobile_TypeInit__FP8MobyType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the driving, snow and sound settings of the snowmobiles and looks up
 * their sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;

extern char D_L08_001F0598[];
extern char D_L08_001F0660[];
extern char D_L08_001F0698[];
extern struct MobyType *D_L08_001F0594;
extern SOUND_ASSET_HANDLE g_smSoundHandle[];
extern const unsigned int D_L08_00224FD8[];

extern void Vehicle_ConfigRefresh__FP13VehicleConfig(void *config);
extern void SnowSpray_RefreshConfig__FP15SnowSprayConfig(void *config);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern void SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(void *config);

void Snowmobile_TypeInit__FP8MobyType(struct MobyType *type)
{
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L08_001F0598);
    SnowSpray_RefreshConfig__FP15SnowSprayConfig(D_L08_001F0660);
    D_L08_001F0594 = type;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_smSoundHandle, 0xCC7FCF15, D_L08_00224FD8, 6);
    SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(D_L08_001F0698);
}
