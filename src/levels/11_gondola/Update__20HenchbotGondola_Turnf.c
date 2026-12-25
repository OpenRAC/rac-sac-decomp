/* Update__20HenchbotGondola_Turnf -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the henchbot towards the enemy target, picks the next state once it faces the
 * target, and keeps the henchbot inside the bounds of its gondola.
 * The result of the bounds test is not used.
 */

extern float sqrtf(float x);

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct HenchbotState {
    char pad_00[0x64];
    float turnAngle;                /* 0x64 */
    float turnSpeed;                /* 0x68 */
    char pad_6C[0x28];
    Moby *gondola;                  /* 0x94 */
} HenchbotState;

struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 position;                  /* 0x30 */
    char pad_40[0x18];
    HenchbotState *state;           /* 0x58 */
};

typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_Turn {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_Turn;

typedef struct TurnConfig {
    int field_00;                   /* 0x00 */
    float facingCos;                /* 0x04 */
    void *spring;                   /* 0x08 */
} TurnConfig;

extern TurnConfig *HenchbotShared_GetTurnConfig__Fv(void);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC4 *position);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *matrix, float *angle,
                                                                       float *speed,
                                                                       const VEC4 *direction,
                                                                       const void *spring);
extern State *HenchbotGondola_GetDesiredState__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC4 *position,
                                                             int clamp);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = Dot(v, v);

    if (!(lengthSquared < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Update__20HenchbotGondola_Turnf(HenchbotGondola_Turn *self, float dt)
{
    Moby *moby = self->machine->moby;
    HenchbotState *state = moby->state;
    TurnConfig *config = HenchbotShared_GetTurnConfig__Fv();
    VEC4 target;
    VEC4 direction;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    Subtract(&direction, &target, &moby->position);
    Normalize(&direction);
    GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &state->turnAngle,
                                                               &state->turnSpeed, &direction,
                                                               config->spring);
    if (Dot(&direction, &moby->forward) >= config->facingCos)
        SetActiveState__12StateMachineP5State(self->machine,
                                              HenchbotGondola_GetDesiredState__FP4Moby(moby));
    Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &moby->position, 1);
}
