/* SkierLaser_Init__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a new laser bolt with the vehicle section it flies through.
 */

struct Moby;

extern void VehicleSection_RegisterDynamicMoby__FP4Moby(struct Moby *moby);

int SkierLaser_Init__FP4Moby(struct Moby *moby)
{
    VehicleSection_RegisterDynamicMoby__FP4Moby(moby);
    return 1;
}
