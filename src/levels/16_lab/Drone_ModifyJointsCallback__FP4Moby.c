/* Drone_ModifyJointsCallback__FP4Moby -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the current state pose the joints, then springs the body rotation to
 * its target and leans the drone by how far its look direction rises.
 * As in the retail code, the lean is first set to the identity, and all of it
 * is then overwritten by the rotation before it is read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

struct StateMachine {
    int unk_00;
};

typedef struct DroneState {
    char pad_00[0x6C];
    QUAT rotation;                          /* 0x6C */
    char pad_7C[0x10];
    QUAT targetRotation;                    /* 0x8C */
    float rotationSpeed[6];                 /* 0x9C */
    QUAT lean;                              /* 0xB4 */
    char pad_C4[0x1C];
    VEC3 direction;                         /* 0xE0 */
    char pad_EC[0x10];
    struct StateMachine machine;            /* 0xFC */
} DroneState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    char pad_2C[0x2C];
    DroneState *state;                      /* 0x58 */
} Moby;

extern void ModifyJointsCallback__12StateMachineP4Moby(struct StateMachine *self, Moby *moby);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static __inline__ void SetRotationX(QUAT *q, float angle)
{
    float s, c;

    SinCos(angle * 0.5f, &s, &c);
    q->x = s;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = c;
}

void Drone_ModifyJointsCallback__FP4Moby(Moby *moby)
{
    DroneState *state = moby->state;
    QUAT lean;
    float angle;
    float low;
    float high;

    ModifyJointsCallback__12StateMachineP4Moby(&state->machine, moby);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->rotation, state->rotationSpeed, &state->targetRotation, 0.5f, 0.5f);
    angle = Dot(&moby->up, &state->direction) * -2.5f;
    low = -0.785398185f;
    high = 0.785398185f;
    angle = *Clamp(&angle, &low, &high);
    SetIdentity(&lean);
    SetRotationX(&lean, angle);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->lean, state->rotationSpeed, &lean, 0.5f, 0.5f);
}
