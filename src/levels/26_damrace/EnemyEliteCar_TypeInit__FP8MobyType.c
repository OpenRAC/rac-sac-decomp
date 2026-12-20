/* EnemyEliteCar_TypeInit__FP8MobyType -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the two vehicle configs and the sound crossfader config for the
 * elite car type, and registers the firecracker entry for built-in id 0.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_2028B8.c.
 */

extern void Vehicle_ConfigRefresh__FP13VehicleConfig(void *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(void *config);
extern unsigned char D_L26_00203A90[];
extern unsigned char D_L26_00203AE0[];
extern unsigned char D_L26_00203B80[];

void EnemyEliteCar_TypeInit__FP8MobyType(void)
{
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L26_00203A90);
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L26_00203AE0);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(D_L26_00203B80);
}
