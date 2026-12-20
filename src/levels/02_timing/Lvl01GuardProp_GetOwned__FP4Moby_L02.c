/* Lvl01GuardProp_GetOwned__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the guard's moby into its owned-state animation, then stores the
 * state value 3 in the flag byte at +0x45.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17CB40.c.
 */

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *self, unsigned int anim, float blend, int loop, int flag, float rate);

void Lvl01GuardProp_GetOwned__FP4Moby(char *object)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(object, 4, 0.125f, 0, 1, 0.0f);
    object[0x45] = 3;
}
