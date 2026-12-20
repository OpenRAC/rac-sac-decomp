/* Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the initialisation to the enemy patrol navigate setup and then
 * stores the alert behaviour data pointer at offset 0x24 of the object.
 */

extern void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(void *self, void *config, void *curve, void *nav, void *params, unsigned int flags, void *moby);

void Init__11AlertPatrolPC17EnemyPatrolConfigP17AlertBehaviorDataP5CurveP8NavigatePC14NavigateParamsUiP4Moby(void *self, void *config, void *behavior, void *curve, void *nav, void *params, unsigned int flags, void *moby)
{
    Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(self, config, curve, nav, params, flags, moby);
    *(void **)((char *)self + 0x24) = behavior;
}
