/* Update__17BasicTurnToTargetf -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the moby about the vertical axis towards its target and goes on to the
 * next state once it faces the target closely enough. The height of the
 * direction is never set: only its two horizontal components are used.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
} Moby;

struct State;
struct SpringParams;

typedef struct StateMachine {
    char pad_00[0x0C];
    VEC2 *velocity;         /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct BasicTurnToTargetConfig {
    unsigned int anim;                  /* 0x00 */
    float facing;                       /* 0x04 */
    const struct SpringParams *spring;  /* 0x08 */
} BasicTurnToTargetConfig;

typedef struct BasicTurnToTarget {
    char pad_00[0x04];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x04];
    const BasicTurnToTargetConfig *config;  /* 0x0C */
    struct State *nextState;                /* 0x10 */
} BasicTurnToTarget;

extern float sqrtf(float x);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speedX, float *speedZ,
    const VEC3 *direction, const struct SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);

static __inline__ void SubtractXZ(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

/* Gives a flat vector the asked length, unless it is too short to have a direction. */
static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.5367431640625e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ float DotXZ(const VEC3 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

void Update__17BasicTurnToTargetf(BasicTurnToTarget *self, float dt)
{
    Moby *moby = self->machine->moby;
    VEC2 *velocity = self->machine->velocity;
    VEC3 direction;

    SubtractXZ(&direction, ENEMYTARGET_GetTargetPos__FUi(0), &moby->matrix.row[3]);
    SetLengthXZ(&direction, 1.0f);
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(&moby->matrix, &velocity->x, &velocity->z, &direction,
                                                           self->config->spring);
    MOBY_Moved__FP4Moby(moby);
    if (DotXZ(&direction, &moby->matrix.row[2]) >= self->config->facing) {
        SetActiveState__12StateMachineP5State(self->machine, self->nextState);
    }
}
