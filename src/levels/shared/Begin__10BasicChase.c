/* Begin__10BasicChase -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the chase: run animation, chase timer, and a word to the enemy
 * controller if there is one.
 */

typedef struct Moby Moby;
typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct ChaseData {
    int timer; /* 0x00 */
} ChaseData;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x04];
    State *active;         /* 0x04 */
    char pad_08[0x04];
    ChaseData *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BasicChaseConfig {
    unsigned int anim;            /* 0x00 */
    float minDistActive;          /* 0x04 */
    float minDist;                /* 0x08 */
    float maxDist;                /* 0x0C */
    const NavigateParams *params; /* 0x10 */
    int duration;                 /* 0x14 */
    int cooldown;                 /* 0x18 */
} BasicChaseConfig;

typedef struct BasicChase {
    char pad_00[0x04];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x04];
    Navigate *navigate;             /* 0x0C */
    const BasicChaseConfig *config; /* 0x10 */
    int cooldown;                   /* 0x14 */
    State *nextState;               /* 0x18 */
    Moby *controller;               /* 0x1C */
    const unsigned char *index;     /* 0x20 */
} BasicChase;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int index);

void Begin__10BasicChase(BasicChase *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    self->machine->data->timer = self->config->duration;
    if (self->controller != 0) {
        EnemyController_StartChase__FP4MobyUi(self->controller, *self->index);
    }
}
