/* Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the EnemyPatrol base with the config, curve and moby, then
 * stores the navigate, navigate-params and flag words into the derived part.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_126998.c.
 */
extern void Init__11EnemyPatrolPC17EnemyPatrolConfigP5CurveP4Moby(char *self, void *config, void *curve, void *moby);

void Init__19EnemyPatrolNavigatePC17EnemyPatrolConfigP5CurveP8NavigatePC14NavigateParamsUiP4Moby(char *self, void *config, void *curve, void *navigate, void *params, unsigned int flags, void *moby) {
    Init__11EnemyPatrolPC17EnemyPatrolConfigP5CurveP4Moby(self, config, curve, moby);
    *(int *)(self + 0x18) = (int)navigate;
    *(int *)(self + 0x1C) = (int)params;
    *(unsigned int *)(self + 0x20) = flags;
}
