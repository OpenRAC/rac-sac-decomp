/* Navigate_GoToPointAnim__FP8NavigateP4MobyPC14NavigateParamsG20NavigateAnimStateIDsUi -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the moby toward the point and forwards the result with the animation
 * set; while the stop animation plays it only waits for its end, then resets
 * the motion and blends to the idle animation.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02FFC0.c.
 */

typedef struct {
    unsigned char b0, b1, b2, b3;
} NavigateAnimStateIDs;

typedef struct Navigate {
    char pad_00[0x1C];
    float f1C;
    int f20;
    int f24;
} Navigate;

struct Moby;

extern int MOBY_GetMobyAnim__FPC4Moby(const struct Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, int a, int b, float blend, float c);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *nav, struct Moby *moby, const void *params, unsigned int flags, float amount);
extern void func_L01_0094C0(struct Moby *moby, int r, NavigateAnimStateIDs s, int cur);

static __inline__ int IsNot(unsigned int result, unsigned int value)
{
    return result != value;
}

static __inline__ void UpdateAnim(struct Moby *moby, int result, const NavigateAnimStateIDs *ids, int current, unsigned char moving)
{
    if (moving) {
        NavigateAnimStateIDs copy = *ids;

        func_L01_0094C0(moby, result, copy, current);
    }
}

unsigned int Navigate_GoToPointAnim__FP8NavigateP4MobyPC14NavigateParamsG20NavigateAnimStateIDsUi(Navigate *nav, struct Moby *moby, const void *params, NavigateAnimStateIDs s, unsigned int flags)
{
    int cur;
    unsigned int r;

    cur = MOBY_GetMobyAnim__FPC4Moby(moby);
    if (cur == s.b2) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) != 0) {
            nav->f1C = 0.0f;
            nav->f24 = 0;
            nav->f20 = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, s.b0, 0, 1, 0.15f, nav->f1C);
        }
        return 5;
    }
    r = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(nav, moby, params, flags, 0.25f);
    UpdateAnim(moby, r, &s, cur, IsNot(r, 2) && IsNot(r, 0));
    return r;
}
