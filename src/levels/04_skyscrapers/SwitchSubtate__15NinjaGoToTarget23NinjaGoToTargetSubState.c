/* SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the substate of the chase: starts its animation, chooses the way to navigate
 * and remembers the speed and the distance when the ninja slows down.
 */

typedef struct AlertBehaviorData AlertBehaviorData;

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                               /* 0x30 */
} Moby;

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

extern const char D_L04_0028ABC0[];
extern const char D_L04_0028ABF0[];
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);

static __inline__ float GetDistanceSq(const VEC2 *target, const VEC3 *pos)
{
    float dx = target->x - pos->x;
    float dz = target->y - pos->z;

    return dx * dx + dz * dz;
}

static __inline__ void CopyVec2(VEC2 *out, const VEC2 *v)
{
    out->x = v->x;
    out->y = v->y;
}

static __inline__ void Stop(Navigate *navigate)
{
    navigate->speed = 0.0f;
    navigate->field_24 = 0.0f;
    navigate->field_20 = 0.0f;
    navigate->turnSpeed = 0.0f;
    navigate->turnAngle = 0.0f;
}

void SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(NinjaGoToTarget *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    NinjaGoToTargetData *data = self->machine->data;

    switch (substate) {
    case 0:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.125f, 0, 1, 0.0f);
        self->config->params = D_L04_0028ABC0;
        Stop(self->navigate);
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.125f, 0, 1, 0.0f);
        data->jumpSpeed = self->navigate->speed;
        data->jumpDistanceSq = GetDistanceSq(&self->navigate->target, &moby->pos);
        CopyVec2(&data->jumpTarget, &self->navigate->target);
        break;
    case 2:
        data->timer = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.125f, 0, 1, 0.0f);
        self->config->params = D_L04_0028ABF0;
        Stop(self->navigate);
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 13, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != 12) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.125f, 0, 1, 0.0f);
        }
        break;
    }
    data->substate = substate;
}
