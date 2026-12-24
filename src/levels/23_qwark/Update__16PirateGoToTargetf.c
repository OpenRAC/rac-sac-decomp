/* Update__16PirateGoToTargetf -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the pirate towards its target. Near its place it stands still when it faces the target and turns towards it otherwise; else it walks.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;
typedef struct SpringParams SpringParams;

typedef struct NavigateState {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} NavigateState;

typedef struct PirateState {
    char pad_00[0x24];
    NavigateState *navigate;        /* 0x24 */
    char pad_28[8];
    Moby *controller;               /* 0x30 */
    unsigned int target;            /* 0x34 */
    unsigned int slot;              /* 0x38 */
} PirateState;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    PirateState *state;             /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct PirateGoToTarget {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} PirateGoToTarget;

extern const SpringParams D_L23_00244B98;

extern float sqrtf(float x);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *controller, unsigned int slot);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void Update__20BasicNavigateToPointf(PirateGoToTarget *self, float dt);

/* Makes the vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC2 *v)
{
    float scale = v->x * v->x + v->y * v->y;
    float one = 1.0f;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

/* The cosine between where the moby looks and the point, seen from above. */
static __inline__ float GetFacing(const Moby *moby, const VEC3 *pos)
{
    VEC2 dir;

    dir.x = pos->x - moby->pos.x;
    dir.y = pos->z - moby->pos.z;
    Normalize(&dir);
    return dir.x * moby->forward.x + dir.y * moby->forward.z;
}

static __inline__ void StandStill(Moby *moby)
{
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != 0) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    }
}

static __inline__ void Walk(Moby *moby)
{
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != 6) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
    }
}

void Update__16PirateGoToTargetf(PirateGoToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    PirateState *state = moby->state;
    int chase = EnemyController_UpdateChase__FP4MobyUi(state->controller, state->slot);

    if (chase == 3) {
        StandStill(moby);
    } else if (chase == 2) {
        if (GetFacing(moby, ENEMYTARGET_GetTargetPos__FUi(state->target)) >= 0.99f) {
            StandStill(moby);
        } else {
            NavigateState *navigate;

            Walk(moby);
            navigate = state->navigate;
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle, ENEMYTARGET_GetTargetPos__FUi(state->target), &D_L23_00244B98);
        }
    } else {
        Walk(moby);
    }
    Update__20BasicNavigateToPointf(self, dt);
}
