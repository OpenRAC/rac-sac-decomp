/* Drone_PostAnimCallback__FP4Moby -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the animation of a drone: runs the callbacks of its states and effects
 * and, while it is armed, sets its gun rotation from the angle between its forward
 * axis and that axis tilted towards the height of the player.
 * The x and z of the first normalized direction are overwritten before they are
 * read, as in the original.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct StateMachine {
    char pad_00[4];
} StateMachine;

typedef struct EffectCallbackManager {
    char pad_00[4];
} EffectCallbackManager;

typedef struct DroneState {
    char pad_00[0x8C];
    QUAT gunRotation;               /* 0x8C */
    char pad_9C[0x5A];
    unsigned char armed;            /* 0xF6 */
    char pad_F7[5];
    StateMachine states;            /* 0xFC */
    char pad_100[0x190];
    EffectCallbackManager effects;  /* 0x290 */
} DroneState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    DroneState *state;              /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self,
                                                            Moby *moby);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern float GU_FindFloorHeightBelowHero__FP4VEC3(VEC3 *point);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *out, float angle, const VEC3 *axis);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Normalizes a vector, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (len2 < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float length = sqrtf(len2);
        float inv = 1.0f / length;

        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ float AngleBetween(const VEC3 *a, const VEC3 *b)
{
    VEC3 normal;

    Cross(&normal, a, b);
    return atan2f(Length(&normal), Dot(a, b));
}

void Drone_PostAnimCallback__FP4Moby(Moby *self)
{
    DroneState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->states, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    if (state->armed) {
        const VEC3 *targetPos = ENEMYTARGET_GetTargetPos__FUi(0);
        VEC3 direction;
        VEC3 target;
        float angle;

        target.x = targetPos->x;
        target.z = targetPos->z;
        target.y = GU_FindFloorHeightBelowHero__FP4VEC3(0) + 0.25f;
        Subtract(&direction, &target, (const VEC3 *)&self->matrix.pos);
        NormalizeOr(&direction, (const VEC3 *)&self->matrix.forward);
        direction.x = self->matrix.forward.x;
        direction.z = self->matrix.forward.z;
        NormalizeOr(&direction, (const VEC3 *)&self->matrix.forward);
        angle = AngleBetween((const VEC3 *)&self->matrix.forward, &direction);
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&state->gunRotation, angle, &G_UpVector);
    }
}
