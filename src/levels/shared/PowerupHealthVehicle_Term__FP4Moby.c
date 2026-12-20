/* PowerupHealthVehicle_Term__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the powerup's particles, then tells its owning crate, if any,
 * that the powerup was taken.
 */

extern void PowerupHealthVehicle_DestroyAllParticles__FP4Moby(char *moby);
extern void CrateHealthVehicle_PowerupStolen__FP4MobyT0(char *crate, char *powerup);

void PowerupHealthVehicle_Term__FP4Moby(char *self)
{
    char *crate;

    PowerupHealthVehicle_DestroyAllParticles__FP4Moby(self);
    crate = *(char **)(*(char **)(self + 0x54) + 0x30);
    if (crate != 0) {
        CrateHealthVehicle_PowerupStolen__FP4MobyT0(crate, self);
    }
}
