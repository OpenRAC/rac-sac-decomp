/* Update__10OperaChasef -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the enemy controller update the chase of this enemy, then moves the enemy
 * to its target point. The result of the controller's update is not used.
 */

typedef struct Moby Moby;

typedef struct OperaEnemyState {
    char pad_00[0x28];
    Moby *controller;               /* 0x28 */
    char pad_2C[4];
    unsigned int controllerIndex;   /* 0x30 */
} OperaEnemyState;

struct Moby {
    char pad_00[0x58];
    OperaEnemyState *state;         /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ChaseConfig {
    unsigned int anim;              /* 0x00 */
} ChaseConfig;

typedef struct OperaChase {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
    const ChaseConfig *config;      /* 0x0C */
} OperaChase;

extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int slot);
extern void Update__20BasicNavigateToPointf(OperaChase *self, float dt);

void Update__10OperaChasef(OperaChase *self, float dt)
{
    OperaEnemyState *state = self->machine->moby->state;

    EnemyController_UpdateChase__FP4MobyUi(state->controller, state->controllerIndex);
    Update__20BasicNavigateToPointf(self, dt);
}
