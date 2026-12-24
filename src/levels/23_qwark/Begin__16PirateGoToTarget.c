/* Begin__16PirateGoToTarget -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the chase of the target in the enemy controller of the pirate.
 */

typedef struct Moby Moby;

typedef struct PirateState {
    char pad_00[0x30];
    Moby *controller;               /* 0x30 */
    char pad_34[4];
    unsigned int slot;              /* 0x38 */
} PirateState;

struct Moby {
    char pad_00[0x58];
    PirateState *state;             /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct PirateGoToTarget {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} PirateGoToTarget;

extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int slot);

void Begin__16PirateGoToTarget(PirateGoToTarget *self)
{
    PirateState *state = self->machine->moby->state;

    EnemyController_StartChase__FP4MobyUi(state->controller, state->slot);
}
