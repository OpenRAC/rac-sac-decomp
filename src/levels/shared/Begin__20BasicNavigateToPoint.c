/* Begin__20BasicNavigateToPoint -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a 0.125 blend of the moby's animation, using the animation
 * index held in the state object.
 */

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *moby, unsigned int anim, float blend, int a, int b, float c);

void Begin__20BasicNavigateToPoint(char *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(*(void **)(*(char **)(self + 0x4) + 0x10), *(unsigned int *)(*(char **)(self + 0xC)), 0.125f, 0, 1, 0.0f);
}
