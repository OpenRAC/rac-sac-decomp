/* Begin__10OperaChase -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the enemy controller that this enemy starts to chase and blends to the
 * chase animation.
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

extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int slot);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Begin__10OperaChase(OperaChase *self)
{
    Moby *moby = self->machine->moby;
    OperaEnemyState *state = moby->state;

    EnemyController_StartChase__FP4MobyUi(state->controller, state->controllerIndex);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
}
