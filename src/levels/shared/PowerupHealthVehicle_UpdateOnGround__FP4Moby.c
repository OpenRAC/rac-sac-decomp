/* PowerupHealthVehicle_UpdateOnGround__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the sphere effect update, the player check and the respawn-crate
 * check for the powerup moby, in that order.
 */

struct Moby;

extern void PowerupHealthVehicle_UpdateSphereEffect__FP4Moby(struct Moby *moby);
extern int PowerupHealthVehicle_CheckAllPlayers__FP4Moby(struct Moby *moby);
extern void PowerupHealthVehicle_CheckRespawnCrate__FP4Moby(struct Moby *moby);

void PowerupHealthVehicle_UpdateOnGround__FP4Moby(struct Moby *moby)
{
    PowerupHealthVehicle_UpdateSphereEffect__FP4Moby(moby);
    PowerupHealthVehicle_CheckAllPlayers__FP4Moby(moby);
    PowerupHealthVehicle_CheckRespawnCrate__FP4Moby(moby);
}
