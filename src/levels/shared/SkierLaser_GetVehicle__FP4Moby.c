/* SkierLaser_GetVehicle__FP4Moby -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_0036D8.c.
 */

typedef struct Moby Moby;

void *VehicleEnemy_GetVehicleEnemy__FP4Moby(Moby *moby);

void *SkierLaser_GetVehicle__FP4Moby(Moby *moby)
{
    return VehicleEnemy_GetVehicleEnemy__FP4Moby(moby);
}
