/* ClankVehicleHover_TypeInit__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the hover firecracker id and refreshes the hover auto-aim and
 * crossfader configs, then initialises the shared race sounds.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_2028B8.c.
 */

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig(void *config);
extern void SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(void *config);
extern void RaceSharedSound_Init__Fv(void);
extern char D_L17_001FABD8[];
extern char D_L17_001FABF0[];

void ClankVehicleHover_TypeInit__Fv(void)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig(D_L17_001FABD8);
    SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(D_L17_001FABF0);
    RaceSharedSound_Init__Fv();
}
