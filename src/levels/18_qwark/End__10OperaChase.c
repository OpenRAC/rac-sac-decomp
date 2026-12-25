/* End__10OperaChase -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the enemy controller that this enemy no longer chases.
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

extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, unsigned int slot);

void End__10OperaChase(OperaChase *self)
{
    OperaEnemyState *state = self->machine->moby->state;

    EnemyController_StopChase__FP4MobyUi(state->controller, state->controllerIndex);
}
