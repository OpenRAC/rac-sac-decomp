/* Update__23Doppleganger_Suspiciousf -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks to the suspicious point, starts over when the point has moved away from
 * the target, and looks around when it can go no further.
 *
 * The target point built before each walk is never read; the original code stores it
 * in both places too.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x14];
    struct DopplegangerParams *params;      /* 0x54 */
    struct DopplegangerState *state;        /* 0x58 */
} Moby;

typedef struct Navigate {
    VEC2 target;                            /* 0x00 */
} Navigate;

typedef struct DopplegangerParams {
    Navigate navigate;                      /* 0x00 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x4C];
    VEC2 suspicionPoint;                    /* 0x4C */
} DopplegangerState;

typedef struct SuspiciousData {
    unsigned int substate;                  /* 0x00 */
} SuspiciousData;

typedef struct StateMachine {
    char pad_00[0xC];
    SuspiciousData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} State;

struct NavigateParams;

extern float G_yClampDist;
extern const struct NavigateParams D_L19_002BA558;
extern const struct NavigateParams D_L19_002BA528;
extern float D_L19_002BA7F0;
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void ChangeSubstate__23Doppleganger_SuspiciousUi(State *state, unsigned int substate);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ float DistanceSquared(const VEC2 *a, const VEC2 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ void SetVector(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Walks towards the target; returns 0 when there is no way left to go. */
static __inline__ int GoToTarget(Navigate *navigate, Moby *moby, const struct NavigateParams *params)
{
    VEC3 target;
    int moving;

    SetVector(&target, navigate->target.x, moby->pos.y, navigate->target.z);
    moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, params, 0, G_yClampDist);
    GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.5f, 0);
    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
    return moving;
}

void Update__23Doppleganger_Suspiciousf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    SuspiciousData *data = self->machine->data;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;

    switch (data->substate) {
    case 0:
        if (!GoToTarget(&params->navigate, moby, &D_L19_002BA558))
            ChangeSubstate__23Doppleganger_SuspiciousUi(self, 2);
        else if (DistanceSquared(&state->suspicionPoint, &params->navigate.target) > Square(D_L19_002BA7F0))
            ChangeSubstate__23Doppleganger_SuspiciousUi(self, 0);
        break;
    case 1:
        if (!GoToTarget(&params->navigate, moby, &D_L19_002BA528))
            ChangeSubstate__23Doppleganger_SuspiciousUi(self, 2);
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ChangeSubstate__23Doppleganger_SuspiciousUi(self, 1);
        break;
    }
}
