/* GoToMoveSubstate__15NinjaGoToTarget -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the way to move: substate 2 when the squared distance to the target point is at
 * most 8, substate 0 otherwise.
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

extern void SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(NinjaGoToTarget *self, unsigned int substate);

static __inline__ float GetDistanceSq(const VEC2 *target, const VEC3 *pos)
{
    float dx = target->x - pos->x;
    float dz = target->y - pos->z;

    return dx * dx + dz * dz;
}

void GoToMoveSubstate__15NinjaGoToTarget(NinjaGoToTarget *self)
{
    if (GetDistanceSq(&self->navigate->target, &self->machine->moby->pos) <= 8.0f) {
        SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 2);
    } else {
        SwitchSubtate__15NinjaGoToTarget23NinjaGoToTargetSubState(self, 0);
    }
}
