/* GenericAnimatedForm_Init__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the first animation of a generic animated object and reports success.
 */

typedef struct Moby Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);

int GenericAnimatedForm_Init__FP4Moby(Moby *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    return 1;
}
