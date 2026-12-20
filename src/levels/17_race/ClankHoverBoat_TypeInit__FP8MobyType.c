/* ClankHoverBoat_TypeInit__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Type setup for the Clank hover boat: stores the type's field at 0x0C in a
 * module global, refreshes the vehicle and spray configs, then initialises the
 * hover, boat effect and race sound systems.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/ClankVehicleTorpedo_TypeInit__FP8MobyType.c.
 */

struct MobyType {
    char pad_00[0xC];
    void *field_0C;   /* 0x0C */
};

extern void *g_cvPMoby;
extern char D_L17_001F9F80[];
extern char D_L17_0032CDF0[];
extern void Vehicle_ConfigRefresh__FP13VehicleConfig(void *config);
extern void BoatSpray_RefreshConfig__FP15BoatSprayConfig(void *config);
extern void BoatEffects_Init__Fv(void);
extern void ClankVehicleHover_TypeInit__Fv(void);
extern void Level06RaceSound_Init__Fv(void);

void ClankHoverBoat_TypeInit__FP8MobyType(struct MobyType *type)
{
    g_cvPMoby = type->field_0C;
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L17_001F9F80);
    BoatSpray_RefreshConfig__FP15BoatSprayConfig(D_L17_0032CDF0);
    BoatEffects_Init__Fv();
    ClankVehicleHover_TypeInit__Fv();
    Level06RaceSound_Init__Fv();
}
