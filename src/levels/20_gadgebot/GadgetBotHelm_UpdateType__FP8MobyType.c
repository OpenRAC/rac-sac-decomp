/* GadgetBotHelm_UpdateType__FP8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the ball-physics dispatcher's post and pre updates on the shared
 * dispatcher block, then clears the module's helm state word.
 */

struct BALLPHYSICS_Dispatcher;

extern void BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(struct BALLPHYSICS_Dispatcher *d);
extern void BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(struct BALLPHYSICS_Dispatcher *d);
extern char D_L20_0033ABB8[];
extern int D_L20_00206A04;

void GadgetBotHelm_UpdateType__FP8MobyType(void *type)
{
    struct BALLPHYSICS_Dispatcher *dispatcher = (struct BALLPHYSICS_Dispatcher *)D_L20_0033ABB8;

    BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(dispatcher);
    BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(dispatcher);
    D_L20_00206A04 = 0;
}
