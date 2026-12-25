/* End__14ControllerWait -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the wait state: stops the chase of the enemy slot this state was set up for.
 */

typedef struct ControllerMoby ControllerMoby;

typedef struct ControllerWaitParams {
    unsigned char slot;             /* 0x00 */
} ControllerWaitParams;

typedef struct ControllerWait {
    char pad_00[0xC];
    ControllerMoby *controller;     /* 0x0C */
    ControllerWaitParams *params;   /* 0x10 */
} ControllerWait;

extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, unsigned int slot);

void End__14ControllerWait(ControllerWait *self)
{
    EnemyController_StopChase__FP4MobyUi(self->controller, self->params->slot);
}
