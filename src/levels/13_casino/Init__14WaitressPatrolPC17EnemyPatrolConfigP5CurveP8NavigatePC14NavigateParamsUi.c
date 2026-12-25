/* Init__14WaitressPatrolPC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the waitress's patrol, passing no moby to the base, and marks her as not hit.
 */

struct EnemyPatrolConfig;
struct Curve;
struct Navigate;
struct NavigateParams;
struct Moby;

typedef struct WaitressPatrol {
    char pad_00[0x2C];
    unsigned char wasHit; /* 0x2C */
} WaitressPatrol;

extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
    void *self, const struct EnemyPatrolConfig *config, struct Curve *curve, struct Navigate *navigate,
    const struct NavigateParams *params, unsigned int flags, struct Moby *moby);

void Init__14WaitressPatrolPC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUi(
    WaitressPatrol *self, const struct EnemyPatrolConfig *config, struct Curve *curve,
    struct Navigate *navigate, const struct NavigateParams *params, unsigned int flags)
{
    Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(
        self, config, curve, navigate, params, flags, 0);
    self->wasHit = 0;
}
