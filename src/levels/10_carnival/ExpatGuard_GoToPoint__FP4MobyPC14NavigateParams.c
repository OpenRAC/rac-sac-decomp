/* ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the breakables close in front of the guard, then walks it on towards its
 * navigation target. Returns whether it is still on the way.
 */

typedef struct Navigate Navigate;
struct NavigateParams;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
} Moby;

extern float G_yClampDist;
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float height, float length, unsigned int flags);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby,
                                                                      const struct NavigateParams *params,
                                                                      unsigned int flags, float yClamp);

int ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(Moby *moby, const struct NavigateParams *params)
{
    Navigate *navigate = moby->navigate;

    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
    return Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, params, 0, G_yClampDist);
}
