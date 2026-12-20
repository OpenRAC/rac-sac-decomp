/* PowerupAmmo_CheckAllPlayers__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_19C6E0.c.
 *
 * Checks the powerup moby against the active player. When the check passes,
 * the moby is sent to go to that player and 1 is returned; otherwise 0.
 */

struct Moby;
struct PLAYER;

extern void *g_pActivePlayer;
extern int PowerupAmmo_CheckToPlayerStatus__FP4MobyP6PLAYER(struct Moby *moby, struct PLAYER *player);
extern void PowerupAmmo_InitGoToPlayer__FP4MobyP6PLAYER(struct Moby *moby, struct PLAYER *player);

int PowerupAmmo_CheckAllPlayers__FP4Moby(struct Moby *moby)
{
    struct PLAYER *player = g_pActivePlayer;
    if (PowerupAmmo_CheckToPlayerStatus__FP4MobyP6PLAYER(moby, player) != 0) {
        PowerupAmmo_InitGoToPlayer__FP4MobyP6PLAYER(moby, player);
        return 1;
    }
    return 0;
}
