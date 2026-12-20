/* ClankVehicleTorpedo_TypeInit__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Type setup for the Clank torpedo vehicle: refreshes its auto-aim and
 * spray configs, registers the firecracker effect and initialises the
 * splash and boat effect systems.
 */

extern void ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig(void *config);
extern void BoatSpray_RefreshConfig__FP15BoatSprayConfig(void *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void Splash_Init__Fv(void);
extern void BoatEffects_Init__Fv(void);
extern char D_L17_001FA068[];
extern char D_L17_001FA0C0[];
extern char D_L17_001FA128[];

void ClankVehicleTorpedo_TypeInit__FP8MobyType(void *type)
{
    ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig(D_L17_001FA068);
    BoatSpray_RefreshConfig__FP15BoatSprayConfig(D_L17_001FA0C0);
    BoatSpray_RefreshConfig__FP15BoatSprayConfig(D_L17_001FA128);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(4);
    Splash_Init__Fv();
    BoatEffects_Init__Fv();
}
