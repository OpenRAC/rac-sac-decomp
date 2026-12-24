/* RATCHET_IsBoltcranking__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the player is cranking a bolt.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B43A8.c.
 */

extern void *g_pRatchetPlayer;
extern int RATCHET_IsBoltcranking__FP7RATCHET(void *value);

int RATCHET_IsBoltcranking__Fv(void) {
    return RATCHET_IsBoltcranking__FP7RATCHET(g_pRatchetPlayer);
}
