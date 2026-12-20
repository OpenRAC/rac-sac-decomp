/* Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the launch animation state: once launched it waits for the
 * animation to finish; otherwise it blends to the launch or idle animation
 * as the launch update and animation state dictate.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_20A480.c.
 */
typedef struct LaunchAnims { unsigned char b0, b1, b2, b3; } LaunchAnims;
typedef struct Launch Launch;
typedef struct Moby Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int Launch_Update__FP6LaunchP7MATRIX4f(Launch *launch, Moby *moby, float f);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float t, int a, int b, float g);

int Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(Launch *self, Moby *moby, float f, unsigned char *st, LaunchAnims c)
{
    if (*st == 2)
        return MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
    if (Launch_Update__FP6LaunchP7MATRIX4f(self, moby, f)) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, c.b2, (float)c.b3 * 0.01f, 0, 1, 0.0f);
        *st = 2;
    } else if (*st == 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        *st = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, c.b1, (float)c.b3 * 0.01f, 0, 1, 0.0f);
    }
    return 0;
}
