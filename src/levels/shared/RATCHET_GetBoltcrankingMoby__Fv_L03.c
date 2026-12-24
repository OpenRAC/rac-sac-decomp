/* RATCHET_GetBoltcrankingMoby__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bolt crank moby while Ratchet is bolt cranking, otherwise null.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B43A8.c.
 */

struct Moby;

extern void *g_pRatchetPlayer;
extern struct Moby *RATCHET_GetBoltcrankingMoby__FP7RATCHET(void *value);

struct Moby *RATCHET_GetBoltcrankingMoby__Fv(void) {
    return RATCHET_GetBoltcrankingMoby__FP7RATCHET(g_pRatchetPlayer);
}
