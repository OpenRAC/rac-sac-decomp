/* Begin__18HenchbotGoToTarget -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts walking to the target: begins the chase of the enemy controller when
 * there is one, picks the gait and starts the navigation.
 */

typedef struct GoToTargetData {
    int unk_00;                         /* 0x00 */
    void *owner;                        /* 0x04 */
} GoToTargetData;

typedef struct StateMachine {
    char pad_00[0xC];
    GoToTargetData *data;               /* 0x0C */
} StateMachine;

typedef struct HenchbotGoToTarget {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x18];
    void *controller;                   /* 0x20 */
    unsigned int chaseId;               /* 0x24 */
} HenchbotGoToTarget;

extern void EnemyController_StartChase__FP4MobyUi(void *controller, unsigned int id);
extern void SetMoveSubstate__18HenchbotGoToTarget(HenchbotGoToTarget *self);
extern void Begin__20BasicNavigateToPoint(void *self);

void Begin__18HenchbotGoToTarget(HenchbotGoToTarget *self)
{
    self->machine->data->owner = self;
    if (self->controller != 0) {
        EnemyController_StartChase__FP4MobyUi(self->controller, self->chaseId);
    }
    SetMoveSubstate__18HenchbotGoToTarget(self);
    Begin__20BasicNavigateToPoint(self);
}
