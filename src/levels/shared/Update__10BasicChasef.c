/* Update__10BasicChasef -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the target, or where the enemy controller sends the enemy. Goes to
 * the next state on arrival, and starts the cooldown when the timer runs out.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;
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

extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int index);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern float G_yClampDist;
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(Moby *moby);

void Update__10BasicChasef(BasicChase *self, float dt)
{
    Moby *moby = self->machine->moby;
    ChaseData *data;
    int arrived;

    if (self->controller != 0) {
        int result = EnemyController_UpdateChase__FP4MobyUi(self->controller, *self->index);

        if ((result == 2 || result == 3) && self->nextState != 0) {
            SetActiveState__12StateMachineP5State(self->machine, self->nextState);
        }
    } else {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, ENEMYTARGET_GetTargetPos__FUi(0), 1);
    }
    arrived = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->config->params, 0, G_yClampDist) == 0;
    MOBY_Moved__FP4Moby(moby);
    if (self->controller == 0 && arrived && self->nextState != 0) {
        SetActiveState__12StateMachineP5State(self->machine, self->nextState);
        return;
    }
    data = self->machine->data;
    if (self->config->cooldown != 0) {
        if (--data->timer <= 0) {
            self->cooldown = self->config->cooldown;
        }
    }
}
