/* PLAYER_GetHitPoints__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the active player's hit point value, as the 64-bit pair the
 * player getter produces.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03B3B0.c
 * (pair return shape).
 */

struct Pair {
    unsigned int low;
    int high;
};

extern void *g_pActivePlayer;
extern struct Pair PLAYER_GetHitPoints__FPC6PLAYER(const void *player);

struct Pair PLAYER_GetHitPoints__Fv(void)
{
    return PLAYER_GetHitPoints__FPC6PLAYER(g_pActivePlayer);
}
