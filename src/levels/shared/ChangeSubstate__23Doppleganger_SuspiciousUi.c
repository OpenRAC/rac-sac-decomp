/* ChangeSubstate__23Doppleganger_SuspiciousUi -- 748 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters a substate: walk to a point near the suspicious place, walk to a random point
 * around the current position, or stop and look around. Entering a walk starts the
 * walking animation at a random time.
 * The first walk copies the current position to a local vector that is not read back. The
 * offset of the target is stored before the position is added and stored again. The result
 * of setting the target is not checked.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Navigate {
    VEC2 target;                            /* 0x00 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    char pad_10[0xC];
    float field_1C;                         /* 0x1C */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
} Navigate;

typedef struct DopplegangerParams {
    Navigate navigate;                      /* 0x00 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x4C];
    VEC2 suspicionPoint;                    /* 0x4C */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    DopplegangerParams *params;             /* 0x54 */
    DopplegangerState *state;               /* 0x58 */
} Moby;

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

extern float D_L19_002BA7F0;
extern float sqrtf(float x);
extern int rand(void);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ float GetLengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ void SubtractXZ(VEC3 *out, const VEC2 *a, const VEC2 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static __inline__ void AddXZ(VEC3 *v, const VEC2 *offset)
{
    v->x += offset->x;
    v->z += offset->z;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

/* Gives the horizontal part of the vector this length, unless it is almost null. */
static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float square = GetLengthSquared(v);

    if (!(square < 9.53674316e-07f)) {
        float scale = length / sqrtf(square);

        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ void StartWalking(Moby *moby)
{
    float duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 6);

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, duration * (rand() * (1.0f / 2147483648.0f)));
}

static __inline__ void StopNavigate(Navigate *navigate)
{
    navigate->field_1C = 0.0f;
    navigate->field_24 = 0.0f;
    navigate->field_20 = 0.0f;
    navigate->field_08 = 0.0f;
    navigate->field_0C = 0.0f;
}

void ChangeSubstate__23Doppleganger_SuspiciousUi(State *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    SuspiciousData *data = self->machine->data;
    DopplegangerParams *params = moby->params;
    DopplegangerState *state = moby->state;
    VEC3 target;

    switch (substate) {
    case 0: {
        VEC2 pos;

        pos.x = moby->pos.x;
        pos.z = moby->pos.z;
        SubtractXZ(&target, &pos, &state->suspicionPoint);
        SetLengthXZ(&target, D_L19_002BA7F0);
        AddXZ(&target, &state->suspicionPoint);
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&params->navigate, &target, 1);
        StartWalking(moby);
        break;
    }
    case 1: {
        float radius = D_L19_002BA7F0;
        float limit;

        target.z = RandomRange(-radius, radius);
        limit = sqrtf(radius * radius - target.z * target.z);
        target.x = RandomRange(-limit, limit);
        target.y = 0.0f;
        target.x += moby->pos.x;
        target.z += moby->pos.z;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&params->navigate, &target, 1);
        StartWalking(moby);
        break;
    }
    case 2:
        StopNavigate(&params->navigate);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, params->navigate.field_1C);
        break;
    }
    data->substate = substate;
}
