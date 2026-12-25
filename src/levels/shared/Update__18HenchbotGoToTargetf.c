/* Update__18HenchbotGoToTargetf -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a henchbot that runs to its target: picks the next state or substate from the
 * chase status, matches the animation rate to the speed, and moves along the path.
 * The clamp of the rate tests the upper limit twice, once for each use of the minimum.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct AnimLayer {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimLayer;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 position;                  /* 0x30 */
    char pad_40[8];
    AnimLayer *anim;                /* 0x48 */
} Moby;

typedef struct Navigate {
    char pad_00[0x1C];
    float speed;                    /* 0x1C */
} Navigate;

typedef struct NavigateParams {
    char pad_00[0x18];
    float animSpeed;                /* 0x18 */
} NavigateParams;

typedef struct NavigateConfig {
    char pad_00[4];
    NavigateParams *params;         /* 0x04 */
} NavigateConfig;

typedef struct GoToConfig {
    NavigateConfig *navigate;       /* 0x00 */
    char pad_04[8];
    float maxDistanceSq;            /* 0x0C */
} GoToConfig;

typedef struct GoToData {
    int phase;                      /* 0x00 */
    void *nextState;                /* 0x04 */
    int substate;                   /* 0x08 */
    int status;                     /* 0x0C */
} GoToData;

typedef struct StateMachine {
    char pad_00[0xC];
    GoToData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGoToTarget {
    void *vtable;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    Navigate *navigate;             /* 0x10 */
    void *reachedState;             /* 0x14 */
    void *finishedState;            /* 0x18 */
    char pad_1C[0xC];
    GoToConfig *config;             /* 0x28 */
} HenchbotGoToTarget;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern int GetChaseStatus__18HenchbotGoToTarget(HenchbotGoToTarget *self);
extern void SetMoveSubstate__18HenchbotGoToTarget(HenchbotGoToTarget *self);
extern void SwitchSubstate__18HenchbotGoToTarget26HenchbotGoToTargetSubstate(HenchbotGoToTarget *self, int substate);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *navigate, VEC2 *target, const VEC4 *position);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int HenchbotShared_IsValidAnimMoveFrame__FP4Moby(Moby *moby);
extern void Update__20BasicNavigateToPointf(HenchbotGoToTarget *self, float dt);

static __inline__ float GetAnimRate(const Moby *moby)
{
    return moby->anim->rate;
}

static __inline__ void SetAnimRate(Moby *moby, float rate)
{
    moby->anim->rate = rate;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(v, lo, hi) MAX(MIN(v, hi), lo)

static __inline__ float Clamp(float v, float lo, float hi)
{
    return CLAMP(v, lo, hi);
}

static __inline__ float DistanceSq(const VEC4 *position, const VEC2 *target)
{
    float dx = position->x - target->x;
    float dz = position->z - target->y;

    return dx * dx + dz * dz;
}

void Update__18HenchbotGoToTargetf(HenchbotGoToTarget *self, float dt)
{
    GoToData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    int status = GetChaseStatus__18HenchbotGoToTarget(self);

    data->status = status;
    if (status == 2) {
        data->nextState = self->reachedState;
    } else if (status == 1) {
        if (data->substate == 3) {
            SetMoveSubstate__18HenchbotGoToTarget(self);
        } else if (data->substate == 2) {
            VEC2 target;

            Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(self->navigate, &target, &moby->position);
            SetAnimRate(moby, self->navigate->speed / self->config->navigate->params->animSpeed);
            SetAnimRate(moby, Clamp(GetAnimRate(moby), 1.0f, 2.0f));
            if (DistanceSq(&moby->position, &target) >= self->config->maxDistanceSq) {
                SwitchSubstate__18HenchbotGoToTarget26HenchbotGoToTargetSubstate(self, 1);
            }
        } else if (data->substate == 1) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 0)) {
                SetMoveSubstate__18HenchbotGoToTarget(self);
            }
        }
    }
    if (HenchbotShared_IsValidAnimMoveFrame__FP4Moby(moby)) {
        Update__20BasicNavigateToPointf(self, dt);
    }
    if (data->nextState == self && data->phase == 2 && self->finishedState != 0) {
        data->nextState = self->finishedState;
    }
}
