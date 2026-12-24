/* RATCHET_GetBoltcrankingProgress__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how far Ratchet has turned the bolt crank.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B43A8.c.
 */

extern void *g_pRatchetPlayer;
extern float RATCHET_GetBoltcrankingProgress__FP7RATCHET(void *value);

float RATCHET_GetBoltcrankingProgress__Fv(void) {
    return RATCHET_GetBoltcrankingProgress__FP7RATCHET(g_pRatchetPlayer);
}
