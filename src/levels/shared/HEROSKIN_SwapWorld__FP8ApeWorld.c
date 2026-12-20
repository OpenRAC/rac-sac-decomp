/* HEROSKIN_SwapWorld__FP8ApeWorld -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the given world the current one: a previously installed world is
 * unloaded first, then the new world is recorded in the static slot.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_18D290.c.
 */

extern void *D_FE_000F4D50;
extern void Unload__8ApeWorld(void *self);

void HEROSKIN_SwapWorld__FP8ApeWorld(void *world)
{
    if (D_FE_000F4D50 != 0) {
        Unload__8ApeWorld(D_FE_000F4D50);
        D_FE_000F4D50 = 0;
    }
    D_FE_000F4D50 = world;
}
