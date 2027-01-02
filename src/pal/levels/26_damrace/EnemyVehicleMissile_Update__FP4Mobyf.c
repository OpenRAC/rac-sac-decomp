/* EnemyVehicleMissile_Update__FP4Mobyf -- 1300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits with its owner until launched, then steers the missile towards its
 * target, moves and spins it, and detonates it when its time is up.
 * The game also adds the offset to the local target position after its last use;
 * that sum is never read. The rate of the turn is counted at 1/50 s, its decay
 * still at 1/60 s.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct MissileState {
    Moby *target;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float turnSpeed[3];         /* 0x08 */
    unsigned char homing;       /* 0x14 */
    unsigned char evaded;       /* 0x15 */
    char pad_16[2];
    VEC3 offset;                /* 0x18 */
} MissileState;

struct Moby {
    VEC3 right;                 /* 0x00 */
    float rightW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 forward;               /* 0x20 */
    float forwardW;
    VEC3 pos;                   /* 0x30 */
    float posW;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    MissileState *state;        /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
};

static __inline__ void VecCopy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

extern Moby *g_cvPMoby;

extern float sqrtf(float x);
extern void EnemyVehicleMissile_Detonate__FP4Moby(Moby *self);
extern VEC3 *VehicleObstacle_GetTargetPos__FP4Moby(Moby *moby);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *current, float *speed, const VEC3 *target, float dt, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *right, VEC3 *up, const VEC3 *forward, const VEC3 *upHint, const VEC3 *rightHint);
extern void EnemyVehicleMissile_Scale__FP4Moby(Moby *self);
extern int ClankHoverCar_IsRolling__FP4Moby(Moby *car);
extern int EnemyVehicleMissile_CheckCollision__FP4MobyPC4VEC3f(Moby *self, const VEC3 *direction, float length);
extern void EnemyVehicleMissile_Emit__FP4MobyfPC4VEC3(Moby *self, float strength, const VEC3 *velocity);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);

static __inline__ void VecAdd(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VecScale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Normalizes a copy of a vector and returns the length it had. */
static __inline__ float Direction(VEC3 *out, const VEC3 *in)
{
    float length;

    VecCopy(out, in);
    length = Length(out);
    VecScale(out, out, 1.0f / length);
    return length;
}

static __inline__ void VecSub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeSafe(VEC3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(length);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float scale = length / Length(in);

    VecScale(out, in, scale);
}

/* Turns a matrix around an axis without moving it. */
static __inline__ void Spin(MATRIX4 *m, const VEC3 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(m, axis->x, axis->y, axis->z, angle);
}

static __inline__ unsigned char IsHoming(const MissileState *state)
{
    return state->homing;
}

/* Converts miles per hour to metres per frame. */
static __inline__ float MilesPerHour(float speed)
{
    return speed * 0.44704f * (1.0f / 50.0f);
}

/* Gives the velocity along a direction: full speed while homing or evaded. */
static __inline__ void GetVelocity(VEC3 *velocity, const VEC3 *forward, const MissileState *state)
{
    float speed;

    if (IsHoming(state) || state->evaded) {
        speed = MilesPerHour(88.0f);
    } else {
        speed = MilesPerHour(44.0f);
    }
    SetLength(velocity, forward, speed);
}

void EnemyVehicleMissile_Update__FP4Mobyf(Moby *self, float dt)
{
    MissileState *state = self->state;
    VEC3 target;
    VEC3 toTarget;
    VEC3 velocity;
    VEC3 direction;
    float length;

    if (self->mode == 0) {
        if (!(state->owner->flags & 1)) {
            EnemyVehicleMissile_Detonate__FP4Moby(self);
        }
        return;
    }
    if (state->target->type->id == 0xC469A500) {
        VecCopy(&target, VehicleObstacle_GetTargetPos__FP4Moby(state->target));
    } else if (state->homing) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &target, 0, 0);
        target.y += 0.3f;
        target.x += 0.25f;
    } else {
        VecAdd(&target, &self->pos, &self->forward);
    }
    VecSub(&toTarget, &target, &self->pos);
    NormalizeSafe(&toTarget);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->forward, state->turnSpeed, &toTarget, 60.0f * (1.0f / 50.0f), 0.36787945f);
    SetLength(&self->forward, &self->forward, 1.0f);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&self->right, &self->up, &self->forward, &self->up, &self->right);
    EnemyVehicleMissile_Scale__FP4Moby(self);
    VecAdd(&target, &target, &state->offset);
    GetVelocity(&velocity, &self->forward, state);
    VecAdd(&velocity, &velocity, &state->offset);
    length = Direction(&direction, &velocity);
    if (ClankHoverCar_IsRolling__FP4Moby(g_cvPMoby) && state->homing) {
        state->homing = 0;
        state->evaded = 1;
    }
    if (EnemyVehicleMissile_CheckCollision__FP4MobyPC4VEC3f(self, &direction, length)) {
        return;
    }
    EnemyVehicleMissile_Emit__FP4MobyfPC4VEC3(self, 1.0f, &velocity);
    VecAdd(&self->pos, &self->pos, &velocity);
    Spin((MATRIX4 *)self, &self->forward, 12.0f * (1.0f / 50.0f));
    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        EnemyVehicleMissile_Detonate__FP4Moby(self);
    }
}
