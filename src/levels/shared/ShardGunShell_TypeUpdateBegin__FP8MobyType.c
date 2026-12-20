/* ShardGunShell_TypeUpdateBegin__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the ball-physics dispatcher's post and pre updates on the shared
 * shard gun shell dispatcher block.
 *
 * Adapted from rac-sac-decomp src/levels/20_gadgebot/GadgetBotHelm_UpdateType__FP8MobyType.c.
 */

extern char g_shardgunShell_physics[];

void BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(void *dispatcher);
void BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(void *dispatcher);

void ShardGunShell_TypeUpdateBegin__FP8MobyType(void *type)
{
    BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(g_shardgunShell_physics);
    BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(g_shardgunShell_physics);
}
