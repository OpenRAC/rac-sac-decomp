/* RoboRatchetCrossbow_Update__FP4Mobyf -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the crossbow state byte is 1 or 2 and its animation has finished
 * a looping check, clears the state and blends to the idle animation.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1B5140.c
 * (state-byte gating shape only).
 */

typedef struct Moby {
    char pad0[0x45];
    unsigned char state45;
} Moby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int a, int b, float c);

void RoboRatchetCrossbow_Update__FP4Mobyf(Moby *moby, float step)
{
    int state = moby->state45;

    if (state < 3) {
        if (state != 0) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                moby->state45 = 0;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
            }
        }
    }
}
