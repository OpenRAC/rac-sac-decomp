/* QWARK_StrafeJointMod_Callback__FP4Moby -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adjusts Qwark's joints after animation: switches between his strafing and
 * walking states and turns his upper body towards the point his blaster aims at.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

typedef struct State {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
    char pad_08[0xC];
} StateMachine;

typedef struct Moby {
    char pad_00[0x48];
    struct HeroSub *sub;                    /* 0x48 */
} Moby;

typedef struct JointMod {
    char pad_00[0xB4];
    QUAT turn;                              /* 0x0B4 */
    char pad_C4[0x44];
    float angle;                            /* 0x108 */
    char pad_10C[4];
    float speed;                            /* 0x110 */
    float accel;                            /* 0x114 */
    float decel;                            /* 0x118 */
    float maxSpeed;                         /* 0x11C */
} JointMod;

typedef struct QWARK {
    char pad_000[0x1AC];
    VEC3 facing;                            /* 0x1AC */
    char pad_1B8[0x18C];
    int state;                              /* 0x344 */
    char pad_348[0x6C];
    Moby *gun;                              /* 0x3B4 */
    char pad_3B8[4];
    JointMod joints;                        /* 0x3BC */
    char pad_4DC[0x5DC];
    StateMachine states;                    /* 0xAB8 */
    char pad_ACC[0xC];
    State moving;                           /* 0xAD8 */
    State fall;                             /* 0xAE4 */
    char pad_AF0[0xC];
    State jump;                             /* 0xAFC */
    char pad_B08[0x78];
    State strafeBack;                       /* 0xB80 */
    char pad_B8C[0x2C];
    VEC3 bonePos;                           /* 0xBB8 */
} QWARK;

typedef struct HeroSub {
    char pad_00[0xB8];
    QWARK *qwark;                           /* 0xB8 */
} HeroSub;

extern const VEC3 D_L11_002C6F18;

extern float sqrtf(float x);
extern int PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f(QWARK *player, int back, int strafing, int onGround, int d, float pitch);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int QwarkBlaster_GetAimPos__FP4MobyP4VEC3(Moby *gun, VEC3 *out);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Moby *matrix, const VEC3 *v);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern void GU_AccelDescel_Ang__FPffT0fff(float *angle, float target, float *speed, float accel, float decel, float maxSpeed);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float angle, const VEC3 *axis);

/* Makes the flat vector v a unit vector; one that is too short becomes the fallback. */
static __inline__ void NormalizeFlatOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->z * v->z;

    if (lengthSq < 9.53674316e-07f) {
        v->x = fallback->x;
        v->z = fallback->z;
    } else {
        float length = sqrtf(lengthSq);
        float scale =
            1.0f / length;

        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ void SubtractFlat(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = 0.0f;
    out->z = a->z - b->z;
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

/* Angle from the facing direction to the point the gun aims at, 30 degrees at
 * most. The gun and the direction are passed by address, like C++ references. */
static __inline__ float GetAimAngle(QWARK *self, Moby *moby, Moby *const *gun, const VEC3 *facing)
{
    float angle = 0.0f;

    if (*gun != 0 && self->state == 0x13) {
        VEC3 aim;
        VEC3 bone;
        VEC3 dir;

        if (QwarkBlaster_GetAimPos__FP4MobyP4VEC3(*gun, &aim)) {
            float lo;
            float hi;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&bone, moby, &self->bonePos);
            SubtractFlat(&dir, &aim, &bone);
            NormalizeFlatOr(&dir, facing);
            angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&dir, facing, 1);
            lo = -0.52359879f;
            hi = 0.52359879f;
            angle = *Clamp(&angle, &lo, &hi);
        }
    }
    return angle;
}

void QWARK_StrafeJointMod_Callback__FP4Moby(Moby *moby)
{
    QWARK *self = moby->sub->qwark;
    StateMachine *states = &self->states;
    State *state = states->current;
    JointMod *joints;
    int onGround = 0;
    int result;
    float angle;

    if (state != &self->fall)
        onGround = state != &self->jump;
    result = PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f(self, state == &self->strafeBack, self->gun != 0, onGround, 0, 0.0f);
    joints = &self->joints;
    if (result == 1)
        SetActiveState__12StateMachineP5State(states, &self->strafeBack);
    else if (result == 0)
        SetActiveState__12StateMachineP5State(states, &self->moving);

    angle = GetAimAngle(self, moby, &self->gun, &self->facing);
    GU_AccelDescel_Ang__FPffT0fff(&joints->angle, angle, &joints->speed, joints->accel, joints->decel, joints->maxSpeed);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&joints->turn, joints->angle, &D_L11_002C6F18);
}
