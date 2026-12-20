/* Arena2Trash_TypeUpdateBegin__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the ball-physics dispatcher's post and pre updates on the arena 2
 * trash dispatcher block.
 *
 * Adapted from rac-sac-decomp src/levels/20_gadgebot/GadgetBotHelm_UpdateType__FP8MobyType.c.
 */

extern char g_Arena2Trash_physics[];

void BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(void *dispatcher);
void BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(void *dispatcher);

void Arena2Trash_TypeUpdateBegin__FP8MobyType(void *type)
{
    BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(g_Arena2Trash_physics);
    BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(g_Arena2Trash_physics);
}
