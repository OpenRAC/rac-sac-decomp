/* Update__15NinjaGoToTargetf -- 1192 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the chase: follows the alert level and the orders of the enemy controller,
 * switches the substates, slides to a stop at the target point and turns towards the
 * player or the point. The results of GU_RotateTowardsPos and Navigate_MakeValidPos
 * are dropped.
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
typedef struct { float x, y, z; } VEC3;
typedef struct SpringParams SpringParams;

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

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;                   /* 0x1A */
    char pad_1C[0x4];
} EnemySlot;

typedef struct NinjaParams {
    char pad_00[0x34];
    struct Moby *alertMoby;                 /* 0x34 */
    struct Moby *controller;                /* 0x38 */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0x1B4];
    char state_1B4[0x4];                    /* 0x1B4 */
    char pad_1B8[0x118];
    unsigned char slot;                     /* 0x2D0 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    NinjaParams *params;                    /* 0x54 */
    void *state;                            /* 0x58 */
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

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;               /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const SpringParams D_L04_0028ABCC;
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point);
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *eyes, const struct Alert_Config *config, Alert_Data *data, const Moby *matrix, unsigned int flags);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int slot);
extern int IsFacingTarget__15NinjaGoToTarget(NinjaGoToTarget *self);
extern void GoToMoveSubstate__15NinjaGoToTarget(NinjaGoToTarget *self);
extern void SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(NinjaGoToTarget *self, unsigned int substate);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *navigate, VEC3 *pos, unsigned char *moved, unsigned int flags);
extern void RobotNinja_Moved__FP4Moby(Moby *moby);
extern void Update__20BasicNavigateToPointf(NinjaGoToTarget *self, float dt);

static __inline__ float GetDistanceSq(const VEC2 *target, const VEC3 *pos)
{
    float dx = target->x - pos->x;
    float dz = target->y - pos->z;

    return dx * dx + dz * dz;
}

static __inline__ int IsThreatLevel(int threat, int level)
{
    return threat == level;
}

static __inline__ EnemySlot *GetSlot(const Moby *controller, unsigned int index)
{
    return (EnemySlot *)controller->state + index;
}

static __inline__ int HasFlag(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsNearZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

/* Moves a position by a distance in the given direction. */
static __inline__ void MoveAlong(VEC3 *pos, const VEC3 *direction, float distance)
{
    pos->x += direction->x * distance;
    pos->y += direction->y * distance;
    pos->z += direction->z * distance;
}

void Update__15NinjaGoToTargetf(NinjaGoToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    NinjaGoToTargetData *data = self->machine->data;
    NinjaParams *params = moby->params;
    NinjaState *state = moby->state;
    int chase;

    GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.25f, 0);
    Alert_SetAlerted__FP4MobyPC4VEC3(params->alertMoby, ENEMYTARGET_GetTargetPos__FUi(0));
    if (!IsThreatLevel(Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(self->behavior->moby, moby, self->behavior->config, self->behavior->alert, moby, 2), 3)) {
        if (moby->mode == 5) {
            data->nextState = state->state_1B4;
        } else {
            switch (self->behavior->alert->threatLevel) {
            case 0:
                data->nextState = self->behavior->idle;
                break;
            case 2:
                data->nextState = self->behavior->searching;
                break;
            case 1:
                data->nextState = self->behavior->suspicious;
                break;
            }
        }
    }
    chase = EnemyController_UpdateChase__FP4MobyUi(params->controller, state->slot);
    data->chaseStatus = chase;
    if (chase == 2) {
        data->nextState = self->reachedState;
    } else if (chase == 3) {
        if (data->substate == 0) {
            SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 1);
            return;
        } else if (data->substate == 2) {
            SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 3);
            return;
        } else if (data->substate == 3) {
            if (IsFacingTarget__15NinjaGoToTarget(self) && MOBY_GetMobyAnim__FPC4Moby(moby) == 13) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
            } else {
                Navigate *navigate = self->navigate;

                GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle, ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex), &D_L04_0028ABCC);
            }
        }
    } else if (data->substate == 3) {
        GoToMoveSubstate__15NinjaGoToTarget(self);
        return;
    } else if (data->substate == 2) {
        data->timer += 1.0f / 25.0f;
        if (data->timer >= 2.5f) {
            SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 0);
            return;
        }
    } else if (data->substate == 0) {
        if (GetDistanceSq(&self->navigate->target, &moby->pos) <= 1.5f) {
            SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 1);
            return;
        }
    }

    if (data->substate == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (HasFlag(GetSlot(params->controller, state->slot)->flags, 1)) {
                data->nextState = self->reachedState;
            } else {
                SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 3);
            }
        } else if (MOBY_GetMobyAnimTime__FPC4Moby(moby) <= 0.5f) {
            unsigned char stopped = IsNearZero(data->jumpDistanceSq);
            float progress;

            if (stopped) {
                progress = 1.0f;
            } else {
                progress = 1.0f - GetDistanceSq(&data->jumpTarget, &moby->pos) / data->jumpDistanceSq;
            }
            MoveAlong(&moby->pos, &moby->forward, Lerp(data->jumpSpeed, 0.0f, progress));
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(params, &moby->pos, 0, 4);
            RobotNinja_Moved__FP4Moby(moby);
        }
    } else if (data->substate == 3) {
        return;
    } else if (data->substate == 4) {
        VEC3 target;

        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->result = 1;
            SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 0);
        }
        target.x = self->navigate->target.x;
        target.z = self->navigate->target.y;
        target.y = moby->pos.y;
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &self->navigate->turnSpeed, &self->navigate->turnAngle, &target, &D_L04_0028ABCC);
    } else {
        Update__20BasicNavigateToPointf(self, dt);
    }
}
