/* PowerupHealthVehicle_CheckAllPlayers__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the active player against the powerup's status; when the check passes,
 * starts the powerup's go-to-player behaviour and reports success.
 */

struct PLAYER;

extern struct PLAYER *g_pActivePlayer;
extern int PowerupHealthVehicle_CheckPlayerStatus__FP4MobyP6PLAYER(void *self, struct PLAYER *player);
extern void PowerupHealthVehicle_InitGoToPlayer__FP4MobyP6PLAYER(void *self, struct PLAYER *player);

int PowerupHealthVehicle_CheckAllPlayers__FP4Moby(void *self)
{
    struct PLAYER *player = g_pActivePlayer;

    if (PowerupHealthVehicle_CheckPlayerStatus__FP4MobyP6PLAYER(self, player)) {
        PowerupHealthVehicle_InitGoToPlayer__FP4MobyP6PLAYER(self, player);
        return 1;
    }
    return 0;
}
