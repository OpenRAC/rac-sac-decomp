/* Update__21HenchbotCarnival_Turnf -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the henchbot towards its target, and picks the next state once it
 * faces the target closely enough.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct TurnState {
    char pad_00[8];
    float speed;            /* 0x08 */
    float angle;            /* 0x0C */
} TurnState;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
    char pad_40[0x14];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;             /* 0x0C */
    struct Moby *moby;      /* 0x10 */
} StateMachine;

typedef struct HenchbotCarnival_Turn {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
} HenchbotCarnival_Turn;

struct SpringParams;

typedef struct TurnConfig {
    int unk_00;
    float facing;           /* 0x04 */
    const struct SpringParams *spring;  /* 0x08 */
} TurnConfig;

extern float sqrtf(float x);
extern TurnConfig *HenchbotShared_GetTurnConfig__Fv(void);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *direction, const struct SpringParams *spring);
extern struct State *HenchbotCarnival_GetDesiredState__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void Update__21HenchbotCarnival_Turnf(HenchbotCarnival_Turn *self, float dt)
{
    Moby *moby = self->machine->moby;
    TurnState *turn = moby->params;
    TurnConfig *config = HenchbotShared_GetTurnConfig__Fv();
    VEC3 target;
    VEC3 direction;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    Subtract(&direction, &target, (VEC3 *)&moby->pos);
    Normalize(&direction);
    GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &turn->speed, &turn->angle, &direction, config->spring);
    if (Dot(&direction, (VEC3 *)&moby->forward) >= config->facing) {
        SetActiveState__12StateMachineP5State(self->machine, HenchbotCarnival_GetDesiredState__FP4Moby(moby));
    }
}
