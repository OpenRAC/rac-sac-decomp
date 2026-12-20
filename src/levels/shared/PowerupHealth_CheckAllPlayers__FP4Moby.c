/* PowerupHealth_CheckAllPlayers__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the active player against the powerup object; when the check passes,
 * starts the go-to-player behaviour and returns 1, otherwise returns 0.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19C6E0.c.
 */

extern int PowerupHealth_CheckPlayerStatus__FP4MobyP6PLAYER(void *self, void *player);
extern void PowerupHealth_InitGoToPlayer__FP4MobyP6PLAYER(void *self, void *player);
extern void *g_pActivePlayer;

int PowerupHealth_CheckAllPlayers__FP4Moby(void *self)
{
    void *player = g_pActivePlayer;

    if (PowerupHealth_CheckPlayerStatus__FP4MobyP6PLAYER(self, player) != 0) {
        PowerupHealth_InitGoToPlayer__FP4MobyP6PLAYER(self, player);
        return 1;
    }
    return 0;
}
