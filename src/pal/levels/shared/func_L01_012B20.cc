/* func_L01_012B20 -- 3428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the camera for one frame. The camera's springs first follow the change
 * of the filtered pose and then their own targets; when the camera is told to
 * snap, the heading, the pitch and the distance jump to them instead. If the
 * camera collides, the eye then goes from its old to its new place in steps of
 * at most 0.9 radius, is pushed out of the world at every step, and is pushed
 * again by a wider sphere through a spring that rests at zero. A wall close to
 * the eye moves the near plane closer. The angles and the distance that result
 * go back into the springs, and a speed that points into the obstacle is
 * reduced, at most to zero. The rates of the springs are counted at 1/25 s, their
 * decays still at 1/30 s.
 * The retail code also fills the w of six planes with a large number, turns the
 * direction from the eye to the camera's centre into three axes and inverts
 * them, and uses none of this; the contacts, the hit and the surfaces that the
 * collision calls fill in are never read either.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0095A8.c.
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

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    void *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct VectorSpring {
    VEC3 pos;                       /* 0x00 */
    float speed;                    /* 0x0C */
    VEC3 target;                    /* 0x10 */
} VectorSpring;

typedef struct FloatSpring {
    float pos;                      /* 0x00 */
    float speed;                    /* 0x04 */
    float target;                   /* 0x08 */
} FloatSpring;

typedef struct CameraDriver {
    char pad_000[0x40];
    unsigned long long flags;       /* 0x040 */
    char pad_048[0x88];
    float maxDistance;              /* 0x0D0 */
    char pad_0D4[0x1B8];
    float nearRadius;               /* 0x28C */
    float farRadius;                /* 0x290 */
    char pad_294[0x38];
    MATRIX3 matrix;                 /* 0x2CC */
    VectorSpring pos;               /* 0x2F0 */
    FloatSpring heading;            /* 0x30C */
    FloatSpring pitch;              /* 0x318 */
    FloatSpring distance;           /* 0x324 */
    VEC3 pushSpeed;                 /* 0x330 */
    float radius;                   /* 0x33C */
    float wideRadius;               /* 0x340 */
    float wallMin;                  /* 0x344 */
    float wallMax;                  /* 0x348 */
    float nearDepthFree;            /* 0x34C */
    float nearDepthWall;            /* 0x350 */
    char pad_354[0x2C];
    QUAT targetRotation;            /* 0x380 */
    VEC3 targetPos;                 /* 0x390 */
    float targetHeading;            /* 0x39C */
    float targetPitch;              /* 0x3A0 */
    float targetDistance;           /* 0x3A4 */
    char pad_3A8[0x18];
    VEC3 movePos;                   /* 0x3C0 */
    float moveHeading;              /* 0x3CC */
    float movePitch;                /* 0x3D0 */
    float moveDistance;             /* 0x3D4 */
} CameraDriver;

extern "C" {

extern CameraDriver D_L01_002D5BA0;
extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);
extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX3 *m, const QUAT *q);

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward,
                                                  const VEC3 *upHint, const VEC3 *leftHint);

extern void VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(MATRIX3 *out, const MATRIX3 *m,
                                                                      int hint);

extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, VEC3 *point, VEC3 *normal, VEC3 *push, float *distance, CollSurfaceInfo *surface,
    const VEC3 *center, float radius, int flags, int b, int c, unsigned int d, int e);

extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, CollSurfaceInfo *surface, const VEC3 *center, float radius, int flags, int a, int b,
    unsigned int c, int d);

extern int MOBYCOLL_StableCollideSphereWithWorld__FP4VEC3PC4VEC3fiii(VEC3 *out, const VEC3 *center,
                                                                     float radius, int flags, int b,
                                                                     int c);

/* Turns a heading, a pitch and a distance around a centre into a position, and back. */
extern void func_L01_00B0A0(VEC3 *out, const MATRIX3 *m, const VEC3 *in, float a, float b, float c);

extern void func_L01_00B1A0(const VEC3 *position, const MATRIX3 *m, const VEC3 *center, float *heading,
                            float *pitch, float *distance);

/* Nonzero while the camera collides with the world. */
extern int func_L01_00EDA0(void);

}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    *out = *v;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float s)
{
    out->x += v->x * s;
    out->y += v->y * s;
    out->z += v->z * s;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float inverse = 1.0f / Length(v);

    Scale(out, v, inverse);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

/* The larger or the smaller of a value and zero. */
static __inline__ float Positive(float value)
{
    return (value + fabsf(value)) * 0.5f;
}

static __inline__ float Negative(float value)
{
    return (value - fabsf(value)) * 0.5f;
}

/* Keeps a value between -limit and limit; both halvings are done together at the end. */
static __inline__ float ClampSymmetric(float value, float limit)
{
    float sum = value - limit + fabsf(value + limit);

    return (sum + limit * 2.0f - fabsf(limit * 2.0f - sum)) * 0.25f;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 2.0f * 3.14159274f;
    else if (angle < -3.14159274f)
        angle += 2.0f * 3.14159274f;
    return angle;
}

/* One frame of a critically damped spring at some offset from its rest; decay is exp(-rate)
 * for a rate counted at 1/30 s. */
static __inline__ float StepSpring(float *speed, float offset, float rate, float decay)
{
    float push = (*speed + offset * rate) * decay;
    float left = push + offset * decay;

    *speed = push - left * rate;
    return left;
}

static __inline__ void StepVector(VEC3 *pos, float *speed, const VEC3 *target, float rate, float decay)
{
    float x = target->x;
    float y = target->y;
    float z = target->z;
    float dx = pos->x - x;
    float dy = pos->y - y;
    float dz = pos->z - z;
    float length = sqrtf(dx * dx + dy * dy + dz * dz);
    float left = StepSpring(speed, length, rate, decay);

    if (left <= 0.0f) {
        *speed = 0.0f;
        pos->x = x;
        pos->y = y;
        pos->z = z;
    } else {
        float scale = left / length;

        pos->x = x + dx * scale;
        pos->y = y + dy * scale;
        pos->z = z + dz * scale;
    }
}

static __inline__ void UpdateVectorSpring(VectorSpring *spring, float rate, float decay)
{
    StepVector(&spring->pos, &spring->speed, &spring->target, rate, decay);
}

/* Steps an angle the short way round towards its target. */
static __inline__ float StepAngle(float angle, float *speed, float target, float rate, float decay)
{
    float offset = WrapAngle(angle - target);

    return WrapAngle(StepSpring(speed, offset, rate, decay) + target);
}

static __inline__ void UpdateAngleSpring(FloatSpring *spring, float rate, float decay)
{
    spring->pos = StepAngle(spring->pos, &spring->speed, spring->target, rate, decay);
}

static __inline__ void UpdateSpring(FloatSpring *spring, float rate, float decay)
{
    float target = spring->target;

    spring->pos = StepSpring(&spring->speed, spring->pos - target, rate, decay) + target;
}

static __inline__ void StepToZero(float *pos, float *speed, float rate, float decay)
{
    *pos = StepSpring(speed, *pos, rate, decay);
}

static __inline__ void SnapSpring(FloatSpring *spring)
{
    spring->pos = spring->target;
    spring->speed = 0.0f;
}

static __inline__ unsigned char IsSnapping(const CameraDriver *driver)
{
    return (unsigned char)(driver->flags >> 9) & 1;
}

static __inline__ void ClearPlanes(VEC4 *plane, const VEC4 *end)
{
    for (; plane != end; plane++)
        plane->w = 1e30f;
}

static __inline__ void LookAlong(MATRIX3 *axes, const VEC3 *forward, const MATRIX3 *hint)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&axes->row[0], &axes->row[1], forward, &hint->row[1],
                                          &hint->row[0]);
    Set(&axes->row[2], forward->x, forward->y, forward->z);
}

/* Reduces a speed that points against a correction, without changing its sign. */
static __inline__ float Brake(float speed, float correction)
{
    if (speed < 0.0f) {
        if (correction > 0.0f)
            return Negative(speed + correction);
    } else if (correction < 0.0f) {
        return Positive(speed + correction);
    }
    return speed;
}

extern "C" void func_L01_012B20(void)
{
    VEC3 oldEye;
    VEC3 eye;
    VEC3 move;
    float length;
    float distance;
    float heading;
    float pitch;
    float turn;
    float tilt;
    float slide;

    func_L01_00B0A0(&oldEye, &D_L01_002D5BA0.matrix, &D_L01_002D5BA0.pos.pos, D_L01_002D5BA0.heading.pos,
                    D_L01_002D5BA0.pitch.pos, D_L01_002D5BA0.distance.pos);
    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&D_L01_002D5BA0.matrix, &D_L01_002D5BA0.targetRotation);
    Copy(&D_L01_002D5BA0.pos.target, &D_L01_002D5BA0.targetPos);
    D_L01_002D5BA0.heading.target = D_L01_002D5BA0.targetHeading;
    D_L01_002D5BA0.pitch.target = D_L01_002D5BA0.targetPitch;
    D_L01_002D5BA0.distance.target = D_L01_002D5BA0.targetDistance;
    D_L01_002D5BA0.pos.pos.x += D_L01_002D5BA0.movePos.x;
    D_L01_002D5BA0.pos.pos.y += D_L01_002D5BA0.movePos.y;
    D_L01_002D5BA0.pos.pos.z += D_L01_002D5BA0.movePos.z;
    D_L01_002D5BA0.heading.pos += D_L01_002D5BA0.moveHeading;
    D_L01_002D5BA0.pitch.pos =
        ClampSymmetric(D_L01_002D5BA0.pitch.pos + D_L01_002D5BA0.movePitch, 1.5207964f);
    D_L01_002D5BA0.distance.pos += D_L01_002D5BA0.moveDistance;
    UpdateVectorSpring(&D_L01_002D5BA0.pos, 50.0f * (1.0f / 25.0f), 0.188875601f);
    if (IsSnapping(&D_L01_002D5BA0)) {
        SnapSpring(&D_L01_002D5BA0.heading);
        SnapSpring(&D_L01_002D5BA0.pitch);
        SnapSpring(&D_L01_002D5BA0.distance);
    } else {
        UpdateAngleSpring(&D_L01_002D5BA0.heading, 35.0f * (1.0f / 25.0f), 0.311403215f);
        UpdateSpring(&D_L01_002D5BA0.pitch, 60.0f * (1.0f / 25.0f), 0.135335281f);
        UpdateSpring(&D_L01_002D5BA0.distance, 30.0f * (1.0f / 25.0f), 0.36787945f);
    }
    if (!func_L01_00EDA0()) {
        Set(&D_L01_002D5BA0.pushSpeed, 0.0f, 0.0f, 0.0f);
        return;
    }

    func_L01_00B0A0(&eye, &D_L01_002D5BA0.matrix, &D_L01_002D5BA0.pos.pos, D_L01_002D5BA0.heading.pos,
                    D_L01_002D5BA0.pitch.pos, D_L01_002D5BA0.distance.pos);
    Sub(&move, &eye, &oldEye);
    length = Length(&move);
    {
        float stride = D_L01_002D5BA0.radius * 0.9f;
        VEC3 step;

        if (stride > 0.1f) {
            float count = floorf(length / stride) + 1.0f;
            float part = 1.0f / count;
            int steps = (int)count;
            int i;

            Scale(&step, &move, part);
            eye = oldEye;
            for (i = 0; i < steps; i++) {
                VEC3 point;
                VEC3 normal;
                VEC3 push;
                CollSurfaceInfo surface;
                float depth;

                Add(&eye, &step);
                MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
                    &eye, &point, &normal, &push, &depth, &surface, &eye, D_L01_002D5BA0.radius, 0x1020,
                    0, 0x10, 0, 1);
            }
        }
    }

    {
        VEC3 look;
        VEC3 forward;
        MATRIX3 axes;
        VEC4 planes[6];
        MATRIX3 inverse;
        VEC3 push;
        float ratio;
        float depth;

        ClearPlanes(planes, planes + 6);
        Sub(&look, &D_L01_002D5BA0.pos.pos, &eye);
        Normalize(&forward, &look);
        LookAlong(&axes, &forward, &D_L01_002D5BA0.matrix);
        VEC_InvertMat3__FP7MATRIX3PC7MATRIX319HintOrthonormalEnum(&inverse, &axes, 0);
        ratio = Lerp(D_L01_002D5BA0.nearRadius / D_L01_002D5BA0.farRadius, 1.0f,
                     D_L01_002D5BA0.distance.pos / D_L01_002D5BA0.maxDistance);
        if (MOBYCOLL_StableCollideSphereWithWorld__FP4VEC3PC4VEC3fiii(
                &push, &eye, D_L01_002D5BA0.wideRadius * ratio, 0x1020, 0, 0x10))
            depth = Length(&push);
        else
            depth = 0.0f;
        if (depth > 0.0009765625f) {
            float over = depth - (D_L01_002D5BA0.wideRadius - D_L01_002D5BA0.radius);
            VEC3 before;
            VEC3 after;
            VEC3 change;
            int i;

            if (over > 0.0f)
                AddScaled(&eye, &push, over / depth);
            Negate(&before, &push);
            after = before;
            for (i = 0; i < 3; i++)
                StepToZero(&after.x + i, &D_L01_002D5BA0.pushSpeed.x + i, 20.0f * (1.0f / 25.0f), 0.513417119f);
            Sub(&change, &after, &before);
            Add(&eye, &change);
        }
    }

    {
        VEC3 hit;
        CollSurfaceInfo surface;
        float wall = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
            &hit, &surface, &eye, D_L01_002D5BA0.wallMax, 0x20, 0, 0x10, 0, 1);

        if (wall < D_L01_002D5BA0.wallMax) {
            float t = Positive((wall - D_L01_002D5BA0.wallMin)
                               * (1.0f / (D_L01_002D5BA0.wallMax - D_L01_002D5BA0.wallMin)));

            CAMERA_SetNearFarDepth__Fff(
                Lerp(D_L01_002D5BA0.nearDepthWall, D_L01_002D5BA0.nearDepthFree, t),
                CAMERA_GetFarDepth__Fv());
        }
    }

    func_L01_00B1A0(&eye, &D_L01_002D5BA0.matrix, &D_L01_002D5BA0.pos.pos, &heading, &pitch, &distance);
    pitch = ClampSymmetric(pitch, 1.4922565f);
    turn = WrapAngle(heading - D_L01_002D5BA0.heading.pos);
    tilt = pitch - D_L01_002D5BA0.pitch.pos;
    slide = distance - D_L01_002D5BA0.distance.pos;
    D_L01_002D5BA0.heading.speed = Brake(D_L01_002D5BA0.heading.speed, turn);
    D_L01_002D5BA0.pitch.speed = Brake(D_L01_002D5BA0.pitch.speed, tilt);
    D_L01_002D5BA0.distance.speed = Brake(D_L01_002D5BA0.distance.speed, slide);
    D_L01_002D5BA0.heading.pos = WrapAngle(D_L01_002D5BA0.heading.pos + turn);
    D_L01_002D5BA0.pitch.pos += tilt;
    D_L01_002D5BA0.distance.pos += slide;
}
