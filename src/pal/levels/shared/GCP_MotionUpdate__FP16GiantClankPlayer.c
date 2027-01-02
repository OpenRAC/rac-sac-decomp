/* GCP_MotionUpdate__FP16GiantClankPlayer -- 1568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the giant Clank player for one frame: springs the walking velocity to
 * the stick, turns the player to the stick or the camera, lets the push
 * velocity decay and adds everything up to the displacement of this frame.
 * As in the retail, the spring stores its new speed before the test that
 * replaces it with zero.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;
} Moby;

typedef struct YawMotion {
    float current;          /* 0x00 */
    float speed;            /* 0x04 */
    float goal;             /* 0x08 */
} YawMotion;

typedef struct MotionParams {
    float speedMin;         /* 0x00 */
    float speedMax;         /* 0x04 */
    float moveRate;         /* 0x08 */
    float moveDecay;        /* 0x0C */
    float turnLimit;        /* 0x10 */
    float turnRate;         /* 0x14 */
    float turnDecay;        /* 0x18 */
} MotionParams;

typedef struct GiantClankPlayer {
    char pad_000[0xAC];
    VEC3 velocity;          /* 0x0AC */
    char pad_0B8[0x1A8];
    Moby *moby;             /* 0x260 */
    char pad_264[0x850];
    MATRIX3 basis;          /* 0xAB4 */
    char pad_AD8[0x10];
    float scale;            /* 0xAE8 */
    char pad_AEC[0x50];
    float stickLength;      /* 0xB3C */
    VEC2 stickDirection;    /* 0xB40 */
    float stickYaw;         /* 0xB48 */
    unsigned char strafes;  /* 0xB4C */
    char pad_B4D[0x3];
    VEC2 walk;              /* 0xB50 */
    float walkSpeed;        /* 0xB58 */
    VEC2 walkGoal;          /* 0xB5C */
    YawMotion yaw;          /* 0xB64 */
    MotionParams motion;    /* 0xB70 */
    VEC3 push;              /* 0xB8C */
    VEC3 displacement;      /* 0xB98 */
    char pad_BA4[0x4];
    float pushSpeed;        /* 0xBA8 */
} GiantClankPlayer;

extern float fabsf(float x);
extern float sqrtf(float x);
extern float cosf(float x);
extern const MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(const GiantClankPlayer *self, const VEC3 *direction);
extern void VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(VEC3 *out, const MATRIX3 *m, const VEC2 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(VEC3 *out, const MATRIX3 *m, const VEC3 *v, int hint);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *upHint, const VEC3 *leftHint);

static __inline__ void Set2(VEC2 *out, float x, float y)
{
    out->x = x;
    out->y = y;
}

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add3(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Scale3(VEC3 *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* Limits a value to -limit .. limit without a branch. */
static __inline__ float ClampSymmetric(float value, float limit)
{
    float twice = (value - limit) + fabsf(limit + value);

    return ((twice + (limit + limit)) - fabsf((limit + limit) - twice)) * 0.25f;
}

/* Critically damped springs: rate and decay already include the time step. */
static __inline__ void SpringVec2(VEC2 *current, float *speed, const VEC2 *goal, float rate, float decay)
{
    float goalX = goal->x;
    float goalY = goal->y;
    float x = current->x - goalX;
    float y = current->y - goalY;
    float length = sqrtf(x * x + y * y);
    float next = (*speed + length * rate) * decay + length * decay;

    *speed = (*speed + length * rate) * decay - next * rate;
    if (next <= 0.0f) {
        *speed = 0.0f;
        current->x = goalX;
        current->y = goalY;
    } else {
        float ratio = next / length;

        current->x = goalX + x * ratio;
        current->y = goalY + y * ratio;
    }
}

static __inline__ void SpringAngle(float *current, float *speed, float goal, float rate, float decay)
{
    float offset = WrapAngle(*current - goal);
    float push = (*speed + offset * rate) * decay;
    float next = push + offset * decay;

    *speed = push - next * rate;
    *current = WrapAngle(next + goal);
}

static __inline__ void SpringYaw(YawMotion *yaw, float rate, float decay)
{
    SpringAngle(&yaw->current, &yaw->speed, yaw->goal, rate, decay);
}

static __inline__ void SpringToZero(VEC3 *v, float *speed)
{
    float lengthSquared = v->x * v->x + v->z * v->z;

    if (lengthSquared > 0.0001f * 0.0001f) {
        float length = sqrtf(lengthSquared);
        float push = (*speed + length * (15.0f * (1.0f / 25.0f))) * 0.60653067f;
        float next = push + length * 0.60653067f;
        float ratio = next / length;

        *speed = push - next * (15.0f * (1.0f / 25.0f));
        v->x *= ratio;
        v->z *= ratio;
    } else {
        v->x = 0.0f;
        v->z = 0.0f;
    }
}

static __inline__ void SetDirection(VEC3 *out, float yaw)
{
    float cosine = cosf(yaw);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (yaw < 0.0f) {
        sine = -sine;
    }
    Set3(out, cosine, 0.0f, sine);
}

void GCP_MotionUpdate__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    VEC3 walk;
    VEC3 heading;
    VEC3 forward;
    VEC3 push;
    Moby *moby;
    float speed;
    float yaw;

    speed = (self->motion.speedMax - self->motion.speedMin) * self->stickLength + self->motion.speedMin;
    Set2(&self->walkGoal, speed * self->stickDirection.x, speed * self->stickDirection.y);
    SpringVec2(&self->walk, &self->walkSpeed, &self->walkGoal, self->motion.moveRate, self->motion.moveDecay);
    VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(&walk, &self->basis, &self->walk);

    yaw = self->yaw.goal;
    if (self->strafes) {
        yaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(self, (const VEC3 *)&CAMDRIVER_GetWorldMatrix__Fv()->row[2]);
    } else if (self->stickLength > 0.001f) {
        yaw = self->stickYaw;
    }
    self->yaw.goal = WrapAngle(self->yaw.goal + ClampSymmetric(WrapAngle(yaw - self->yaw.goal), self->motion.turnLimit));
    SpringYaw(&self->yaw, self->motion.turnRate, self->motion.turnDecay);

    SetDirection(&heading, self->yaw.current);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&forward, &self->basis, &heading);
    moby = self->moby;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22((VEC3 *)&moby->matrix.row[0], (VEC3 *)&moby->matrix.row[1], &forward, &self->basis.row[1], &self->basis.row[0]);
    CopyVec3((VEC3 *)&moby->matrix.row[2], &forward);

    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&push, &self->basis, &self->push, 0);
    SpringToZero(&push, &self->pushSpeed);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&self->push, &self->basis, &push);

    Add3(&self->displacement, &walk);
    Add3(&self->displacement, &self->push);
    Scale3(&self->displacement, self->scale);
    CopyVec3(&self->velocity, &self->displacement);
}
