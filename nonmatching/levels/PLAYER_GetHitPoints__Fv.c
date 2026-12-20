/* PLAYER_GetHitPoints__Fv -- 100 bytes. LEVEL1.REL 0x17B450 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x3B; 1 of 25 words differ.
 * Everything else matches retail; the only divergence is the 32-bit mask
 * constant, built with a load-upper-immediate in the attempt where retail
 * uses an add-immediate of minus one before the shift. This is a constant
 * materialization mismatch, the same one seen in the per-player getter.
 *
 * Returns the active player's hit points by calling the per-player getter
 * with the global active-player pointer and passing back the two-word
 * struct result.
 *
 * Reopen once the per-player getter's mask form is solved, since the same
 * constant synthesis problem appears in both; alternatively try returning
 * through a 64-bit integer type or a union so the repack uses a different
 * constant path.
 */
/* PLAYER_GetHitPoints__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the hit points of the active player as a two-word value.
 * Adapted from Size Matters src/levels/01_pokitaru/LEVEL_01_03B3B0.c.
 */

struct Pair {
    unsigned int low;
    int high;
};

extern void *g_pActivePlayer;
extern struct Pair PLAYER_GetHitPoints__FPC6PLAYER(void *player);

struct Pair PLAYER_GetHitPoints__Fv(void)
{
    return PLAYER_GetHitPoints__FPC6PLAYER(g_pActivePlayer);
}
