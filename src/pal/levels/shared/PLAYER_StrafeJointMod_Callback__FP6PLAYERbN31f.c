/* PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f -- 3012 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the hips, waist and chest of a player who strafes or keeps facing a target. The camera
 * direction, flattened to the ground, is the way the player looks. While he strafes, the angle of the
 * lower body comes from the way he moves and the locked target, its sign from the side on which that
 * target or the camera direction lies, and the rotation is corrected by the turn of his moby since the
 * last call. The result is a smoothed rotation for the root, waist and chest, plus the new body direction.
 * Returns 0 when he moves and his aim is within 110 degrees of the camera direction, 1 when he stands with
 * the stick held back and is turned further away than 120 degrees, 2 otherwise.
 *
 * While the player moves, two values are set and never read: the angle between the camera direction and
 * the locked target, which gets its sign like the angle of the body, and `side` when nothing is locked.
 * The retail code still measures the first one. The compiler removes the rest, which shows only in the
 * registers and in a zero that is loaded again.
 *
 * As in the retail code, the camera is asked for twice, once for the test and once for the value; the
 * height of its direction is copied and then cleared; `side` is set to zero again when he moves with a
 * locked target; `strafing` is tested a second time; the weapon mode is asked for without a use; and,
 * when he does not strafe, the third component of the turned axis is stored and never read.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

typedef struct MATRIX4 {
    VEC3 left; float leftW;                 /* 0x00 */
    VEC3 up; float upW;                     /* 0x10 */
    VEC3 at; float atW;                     /* 0x20 */
    VEC3 pos; float posW;                   /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct GamePad {
    char pad_00[0x40];
    unsigned short hideAim;                 /* 0x40 */
    unsigned short hideBack;                /* 0x42 */
} GamePad;

/* An angle that follows a target with bounded acceleration. */
typedef struct AngleSpring {
    float angle;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float accel;                            /* 0x0C */
    float decel;                            /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} AngleSpring;

typedef struct StrafeJoints {
    char pad_000[0x3A];
    unsigned char started;                  /* 0x03A */
    char pad_03B;
    VEC3 lastAt;                            /* 0x03C */
    char pad_048[0x14];
    QUAT root;                              /* 0x05C */
    char pad_06C[0x10];
    QUAT turn;                              /* 0x07C */
    QUAT turnTarget;                        /* 0x08C */
    float turnSpeed[6];                     /* 0x09C */
    QUAT waist;                             /* 0x0B4 */
    char pad_0C4[0x24];
    QUAT chest;                             /* 0x0E8 */
    char pad_0F8[0x40];
    AngleSpring waistTurn;                  /* 0x138 */
    AngleSpring chestTurn;                  /* 0x150 */
    AngleSpring extraTurn;                  /* 0x168 */
    AngleSpring pitch;                      /* 0x180 */
    float strafeAngle;                      /* 0x198 */
    int unk_19C;
    float strafeSpeed;                      /* 0x1A0 */
} StrafeJoints;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x54];
    unsigned int buttons;                   /* 0x094 */
    char pad_098[0x4];
    float stickX;                           /* 0x09C */
    float stickY;                           /* 0x0A0 */
    char pad_0A4[0x28];
    VEC3 aimDir;                            /* 0x0CC */
    char pad_0D8[0x20];
    VEC3 moveDir;                           /* 0x0F8 */
    char pad_104[0x4];
    VEC3 stickDir;                          /* 0x108 */
    char pad_114[0x8C];
    VEC3 bodyDir;                           /* 0x1A0 */
    VEC3 lockDir;                           /* 0x1AC */
    float strafeTime;                       /* 0x1B8 */
    char pad_1BC[0xA4];
    Moby *moby;                             /* 0x260 */
    unsigned int abilities;                 /* 0x264 */
    char pad_268[0x154];
    StrafeJoints joints;                    /* 0x3BC */
} PLAYER;

extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const MATRIX4 g_identityMatrix;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_cam_HasBeenUpdated;
extern GamePad *pGV;
extern float sqrtf(float x);
extern float floorf(float x);
extern float atan2f(float y, float x);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalize);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *out, float angle, const VEC3 *axis);
extern void Quat_Multiply__FP4QUATPC4QUATT1(QUAT *out, const QUAT *a, const QUAT *b);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *q, float *speed, const QUAT *target, float time, float damping);
extern void GU_AccelDescel_Ang__FPffT0fff(float *angle, float target, float *speed, float accel, float decel, float maxSpeed);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle);

static __inline__ void Vec3Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Vec3Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Vec3Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Vec3Length(const VEC3 *v)
{
    return sqrtf(Vec3Dot(v, v));
}

/* Angle from a to b around an axis. */
static __inline__ float SignedAngle(const VEC3 *a, const VEC3 *b, const VEC3 *axis)
{
    VEC3 cross;
    float length;
    float sign;

    Vec3Cross(&cross, a, b);
    length = Vec3Length(&cross);
    sign = 1.0f;
    if (Vec3Dot(axis, &cross) < 0.0f)
        sign = -1.0f;
    return atan2f(length * sign, Vec3Dot(a, b));
}

static __inline__ void Vec3Normalize(VEC3 *v)
{
    Vec3Scale(v, v, 1.0f / sqrtf(Vec3Dot(v, v)));
}

static __inline__ void Vec3NormalizeSafe(VEC3 *v, const VEC3 *fallback, float epsilon)
{
    float square = Vec3Dot(v, v);

    if (square < epsilon)
        Vec3Copy(v, fallback);
    else
        Vec3Scale(v, v, 1.0f / sqrtf(square));
}

static __inline__ void QuatSet(QUAT *q, float x, float y, float z, float w)
{
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

/* Turn a rotation around an axis. */
static __inline__ void TurnAround(float angle, const VEC3 *axis, QUAT *q)
{
    QUAT turn;

    QuatSet(&turn, 0.0f, 0.0f, 0.0f, 1.0f);
    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&turn, angle, axis);
    Quat_Multiply__FP4QUATPC4QUATT1(q, &turn, q);
}

/* First row of the matrix of a rotation. */
static __inline__ void QuatGetLeft(VEC3 *out, const QUAT *q)
{
    Vec3Set(out,
            1.0f - 2.0f * (q->y * q->y + q->z * q->z),
            2.0f * (q->x * q->y + q->z * q->w),
            2.0f * (q->x * q->z - q->y * q->w));
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

int PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f(PLAYER *self, int moving, int strafing, int canTurn, int unused, float pitch)
{
    int result = 2;
    int locked = 0;
    float angle;
    VEC3 cameraAt;
    StrafeJoints *joints;
    const MATRIX4 *camera;
    const VEC3 *forward;

    camera = GetCameraMatrix() ? GetCameraMatrix() : &g_identityMatrix;
    Vec3Copy(&cameraAt, &camera->at);
    cameraAt.y = 0.0f;
    Vec3NormalizeSafe(&cameraAt, &G_UpVector, 9.5367431640625e-07f);
    forward = &cameraAt;
    joints = &self->joints;
    angle = 0.0f;
    if (((self->abilities >> 20) & 1) && (self->abilities & 0x1000) && strafing) {
        float side;
        float turn;
        float dot;

        locked = 1;
        side = 0.0f;
        if (moving) {
            Vec3Normalize(&self->moveDir);
            if (self->abilities & 0x20000) {
                turn = VEC_AngleBetweenVectors__FPC4VEC3T0b(forward, &self->lockDir, 1);
                side = 0.0f;
                if (VEC_AngleBetweenVectors__FPC4VEC3T0b(forward, &self->aimDir, 1) < 1.9198622f)
                    result = 0;
                angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->lockDir, &self->moveDir, 1);
                dot = Vec3Dot(&self->moby->matrix.left, &self->lockDir);
                if (dot < 0.0f)
                    turn = -turn;
                if (dot < 0.0f)
                    angle = -angle;
            } else {
                if (VEC_AngleBetweenVectors__FPC4VEC3T0b(forward, &self->aimDir, 1) < 1.9198622f)
                    result = 0;
                angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(forward, &self->moby->matrix.at, 1);
                side = angle;
                if (Vec3Dot(&self->moby->matrix.left, forward) < 0.0f)
                    angle = -angle;
                joints->strafeSpeed = 0.0f;
                joints->strafeAngle = angle;
            }
        } else {
            Vec3Normalize(&self->moveDir);
            if (self->abilities & 0x20000) {
                angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->lockDir, &self->moveDir, 1);
                turn = VEC_AngleBetweenVectors__FPC4VEC3T0b(forward, &self->moveDir, 1);
                side = Vec3Dot(&self->moby->matrix.left, &self->lockDir);
            } else {
                angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(forward, &self->moby->matrix.at, 1);
                turn = angle;
                if (pGV->hideAim ? (self->buttons & 2) != 0 : self->stickX < 0.0f)
                    WEAPON_GetCurrWeapMode__FP6PLAYER(self);
                if (self->buttons & 0x300)
                    self->abilities &= ~0x100000;
                side = Vec3Dot(&self->moby->matrix.left, forward);
                if (side < 0.0f)
                    joints->strafeAngle = -angle;
                else
                    joints->strafeAngle = angle;
                joints->strafeSpeed = 0.0f;
            }
            if (canTurn && ((pGV->hideBack && self->stickY < -0.1f) || (pGV->hideAim ? (self->buttons & 8) != 0 : self->stickY < 0.0f))
                && strafing) {
                if (turn > 2.0943952f) {
                    result = 1;
                    self->strafeTime = 0.0f;
                } else if (self->strafeTime >= 30.0f) {
                    Vec3Normalize(&self->stickDir);
                    if (VEC_AngleBetweenVectors__FPC4VEC3T0b(forward, &self->stickDir, 1) > 2.0943952f
                        && VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->moveDir, &self->stickDir, 1) > 1.5707964f) {
                        self->strafeTime = 0.0f;
                        result = 1;
                    }
                }
            }
            if (side < 0.0f)
                angle = -angle;
        }
        if (joints->started) {
            VEC3 at;

            at.x = self->moby->matrix.at.x;
            at.y = 0.0f;
            at.z = self->moby->matrix.at.z;
            {
                float bodyTurn = SignedAngle(&at, &joints->lastAt, &G_UpVector);

                TurnAround(bodyTurn, &G_AtVector, &joints->turn);
            }
        }
        joints->started = 1;
        joints->lastAt.x = self->moby->matrix.at.x;
        joints->lastAt.z = self->moby->matrix.at.z;
    } else if (self->abilities & 0x20000) {
        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->lockDir, &self->matrix.at, 1);
        if (Vec3Dot(&self->matrix.left, &self->lockDir) < 0.0f)
            angle = -angle;
    }

    Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&joints->turnTarget, angle, &G_AtVector);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&joints->turn, joints->turnSpeed, &joints->turnTarget, 10.0f * (1.0f / 25.0f), 0.6065307f);
    joints->root = joints->turn;
    GU_AccelDescel_Ang__FPffT0fff(&joints->extraTurn.angle, joints->extraTurn.target, &joints->extraTurn.speed, joints->extraTurn.accel, joints->extraTurn.decel, joints->waistTurn.maxSpeed);
    GU_AccelDescel_Ang__FPffT0fff(&joints->waistTurn.angle, joints->waistTurn.target, &joints->waistTurn.speed, joints->waistTurn.accel, joints->waistTurn.decel, joints->waistTurn.maxSpeed);
    {
        QUAT q;
        VEC3 part;
        float total = joints->waistTurn.angle + joints->extraTurn.angle;

        total -= floorf(total * 0.15915494f + 0.5f) * 6.2831855f;
        QuatSet(&q, 0.0f, 0.0f, 0.0f, 1.0f);
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&q, total, &G_AtVector);
        Quat_Multiply__FP4QUATPC4QUATT1(&joints->waist, &joints->waist, &q);
        GU_AccelDescel_Ang__FPffT0fff(&joints->chestTurn.angle, joints->chestTurn.target, &joints->chestTurn.speed, joints->chestTurn.accel, joints->chestTurn.decel, joints->chestTurn.maxSpeed);
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&q, joints->chestTurn.angle, &G_AtVector);
        Quat_Multiply__FP4QUATPC4QUATT1(&joints->chest, &joints->chest, &q);
        GU_AccelDescel_Ang__FPffT0fff(&joints->pitch.angle, pitch, &joints->pitch.speed, joints->pitch.accel, joints->pitch.decel, joints->pitch.maxSpeed);
        Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&q, joints->pitch.angle, &G_UpVector);
        Quat_Multiply__FP4QUATPC4QUATT1(&joints->root, &joints->root, &q);
        if (locked) {
            float height;

            Vec3Copy(&self->bodyDir, forward);
            height = Vec3Dot(&self->bodyDir, &self->matrix.up);
            Vec3Scale(&part, &self->matrix.up, height);
            Vec3Sub(&self->bodyDir, &self->bodyDir, &part);
        } else {
            float yaw;

            QuatGetLeft(&part, &joints->turn);
            yaw = atan2f(part.y, part.x);
            VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&self->bodyDir, &self->moveDir, &G_UpVector, yaw);
        }
    }
    return result;
}
