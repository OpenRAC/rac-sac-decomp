/* SCRN_NOSCREEN_Render__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the registered experience callback with the given amount, when
 * one is registered.
 *
 * Adapted from src/levels/shared/MOBY_GiveXP__Fi.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern void (*D_L01_00254FA4)(int xp);

void SCRN_NOSCREEN_Render__Fv(int xp)
{
    if (D_L01_00254FA4) {
        D_L01_00254FA4(xp);
    }
}
