/* WaitressTray_TypeUpdateBegin__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the ball-physics dispatcher's post and pre updates on the waitress
 * tray dispatcher block.
 *
 * Adapted from rac-sac-decomp src/levels/20_gadgebot/GadgetBotHelm_UpdateType__FP8MobyType.c.
 */

extern char g_WaitressTray_physics[];

void BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(void *dispatcher);
void BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(void *dispatcher);

void WaitressTray_TypeUpdateBegin__FP8MobyType(void *type)
{
    BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(g_WaitressTray_physics);
    BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(g_WaitressTray_physics);
}
