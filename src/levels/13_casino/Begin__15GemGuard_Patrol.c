/* Begin__15GemGuard_Patrol -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base patrol begin for the guard, then blends the guard's moby
 * into its patrol animation.
 */

extern void Begin__11EnemyPatrol(char *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *moby, unsigned int anim, float blend,
                                               int flag_a, int flag_b, float start);

void Begin__15GemGuard_Patrol(char *self)
{
    char *moby;

    moby = *(char **)(*(char **)(self + 0x4) + 0x10);
    Begin__11EnemyPatrol(self);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
}
