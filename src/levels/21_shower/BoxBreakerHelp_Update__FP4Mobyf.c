/* BoxBreakerHelp_Update__FP4Mobyf -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the box breaker help moby: it destroys itself unless
 * a pause screen is currently showing.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_1C3640.c.
 */

struct Moby;

extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int a, int b, int c);

void BoxBreakerHelp_Update__FP4Mobyf(struct Moby *self, float dt)
{
    if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
