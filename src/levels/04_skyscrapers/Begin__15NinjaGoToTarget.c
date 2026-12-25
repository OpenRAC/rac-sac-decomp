/* Begin__15NinjaGoToTarget -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the chase: raises the alert to its third level, tells the enemy controller
 * and picks the first substate.
 */

struct Moby;
struct Alert_Config;

typedef struct Alert_Data {
    char pad_00[0x10];
    int threatLevel;                        /* 0x10 */
} Alert_Data;

typedef struct AlertBehaviorData {
    Alert_Data *alert;                      /* 0x00 */
    const struct Alert_Config *config;      /* 0x04 */
    struct Moby *moby;                      /* 0x08 */
    void *idle;                             /* 0x0C */
    void *suspicious;                       /* 0x10 */
    void *searching;                        /* 0x14 */
} AlertBehaviorData;

typedef struct { float x, y; } VEC2;

typedef struct Navigate {
    VEC2 target;                            /* 0x00 */
    float turnSpeed;                        /* 0x08 */
    float turnAngle;                        /* 0x0C */
    char pad_10[0xC];
    float speed;                            /* 0x1C */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
} Navigate;

typedef struct BasicNavigateToPointConfig {
    char pad_00[0x4];
    const void *params;                     /* 0x04 */
} BasicNavigateToPointConfig;

typedef struct NinjaGoToTargetData {
    int result;                             /* 0x00 */
    int chaseStatus;                        /* 0x04 */
    unsigned int substate;                  /* 0x08 */
    void *nextState;                        /* 0x0C */
    float timer;                            /* 0x10 */
    float jumpSpeed;                        /* 0x14 */
    float jumpDistanceSq;                   /* 0x18 */
    VEC2 jumpTarget;                        /* 0x1C */
} NinjaGoToTargetData;

typedef struct NinjaParams {
    char pad_00[0x34];
    struct Moby *alertMoby;                 /* 0x34 */
    struct Moby *controller;                /* 0x38 */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0x34];
    Alert_Data alert;                       /* 0x34 */
    AlertBehaviorData behavior;             /* 0x48 */
    char pad_60[0x154];
    char state_1B4[0x4];                    /* 0x1B4 */
    char pad_1B8[0x118];
    unsigned char slot;                     /* 0x2D0 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x54];
    NinjaParams *params;                    /* 0x54 */
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaGoToTargetData *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;


typedef struct NinjaGoToTarget {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    BasicNavigateToPointConfig *config;     /* 0x0C */
    Navigate *navigate;                     /* 0x10 */
    void *reachedState;                     /* 0x14 */
    void *failedState;                      /* 0x18 */
    unsigned int flags;                     /* 0x1C */
    AlertBehaviorData *behavior;            /* 0x20 */
} NinjaGoToTarget;

extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *alertMoby, Moby *moby, Alert_Data *alert, int level, const void *pos);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int slot);
extern void GoToMoveSubstate__15NinjaGoToTarget(NinjaGoToTarget *self);

void Begin__15NinjaGoToTarget(NinjaGoToTarget *self)
{
    Moby *moby = self->machine->moby;
    NinjaGoToTargetData *data = self->machine->data;
    NinjaState *state = moby->state;
    NinjaParams *params = moby->params;

    state->behavior.idle = state->state_1B4;
    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertMoby, moby, &state->alert, 3, 0);
    EnemyController_StartChase__FP4MobyUi(params->controller, state->slot);
    GoToMoveSubstate__15NinjaGoToTarget(self);
    data->nextState = self;
}
