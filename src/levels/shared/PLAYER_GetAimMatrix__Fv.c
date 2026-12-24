/* PLAYER_GetAimMatrix__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the aim matrix of the active player.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B43A8.c.
 */

extern void *g_pActivePlayer;
struct MATRIX4;

extern struct MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(void *value);

struct MATRIX4 *PLAYER_GetAimMatrix__Fv(void) {
    return PLAYER_GetAimMatrix__FP6PLAYER(g_pActivePlayer);
}
