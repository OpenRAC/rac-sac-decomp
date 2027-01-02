/* func_L01_013C48 -- 1800 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the follow camera: advances its critically damped springs, works out
 * the pitch and yaw towards the smoothed look-at point in the space of the
 * goal basis, and rebuilds the camera matrix from the resulting direction.
 * The rates of the springs are counted at 1/25 s, their decays still at 1/30 s.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct FloatSpring {
    float value;                /* 0x00 */
    float velocity;             /* 0x04 */
    float goal;                 /* 0x08 */
} FloatSpring;

typedef struct VectorSpring {
    VEC3 value;                 /* 0x00 */
    float velocity;             /* 0x0C */
    VEC3 goal;                  /* 0x10 */
} VectorSpring;

typedef struct CameraGoal {
    MATRIX3 basis;              /* 0x000 */
    char pad_024[0xF4];
    VEC3 target;                /* 0x118 */
    char pad_124[0x80];
    FloatSpring height;         /* 0x1A4 */
    FloatSpring side;           /* 0x1B0 */
    FloatSpring ahead;          /* 0x1BC */
    char pad_1C8[0x8];
    float azimuth;              /* 0x1D0 */
    FloatSpring blend;          /* 0x1D4 */
    VectorSpring follow;        /* 0x1E0 */
    char pad_1FC[0xA0];
    VEC3 focus;                 /* 0x29C */
} CameraGoal;

typedef struct Camera {
    VEC3 left;                  /* 0x00 */
    char pad_0C[0x4];
    VEC3 up;                    /* 0x10 */
    char pad_1C[0x4];
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    CameraGoal goal;            /* 0x54 */
} Camera;

extern Camera D_L01_002D5BA0;

extern float sqrtf(float x);
extern float asinf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(VEC3 *out, const MATRIX3 *m, const VEC3 *v, int hint);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *worldUp);

static __inline__ const VEC3 *Row(const MATRIX3 *m, int i)
{
    return &m->row[i];
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    *out = *in;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void AddScaled2(VEC3 *out, const VEC3 *base, const VEC3 *a, float s, const VEC3 *b, float t)
{
    out->x = base->x + a->x * s + b->x * t;
    out->y = base->y + a->y * s + b->y * t;
    out->z = base->z + a->z * s + b->z * t;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* One frame of a critically damped spring; decay is exp(-rate) for a rate counted at 1/30 s. */
static __inline__ void UpdateSpring(float *value, float *velocity, float goal, float rate, float decay)
{
    float offset = *value - goal;
    float speed = (*velocity + offset * rate) * decay;
    float next = speed + offset * decay;

    *value = next + goal;
    *velocity = speed - next * rate;
}

static __inline__ void AdvanceSpring(FloatSpring *spring, float rate, float decay)
{
    UpdateSpring(&spring->value, &spring->velocity, spring->goal, rate, decay);
}

static __inline__ void UpdateVectorSpring(VEC3 *value, float *velocity, const VEC3 *goal, float rate, float decay)
{
    float goalX = goal->x;
    float goalY = goal->y;
    float goalZ = goal->z;
    float x = value->x - goalX;
    float y = value->y - goalY;
    float z = value->z - goalZ;
    float length = sqrtf(x * x + y * y + z * z);
    float speed = (*velocity + length * rate) * decay;
    float next = speed + length * decay;

    *velocity = speed - next * rate;
    if (next <= 0.0f) {
        *velocity = 0.0f;
        value->x = goalX;
        value->y = goalY;
        value->z = goalZ;
    } else {
        float scale;

        scale = next / length;
        value->x = goalX + x * scale;
        value->y = goalY + y * scale;
        value->z = goalZ + z * scale;
    }
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 6.28318548f;
    else if (angle < -3.14159274f)
        angle += 6.28318548f;
    return angle;
}

/* The sine of an angle whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    return s;
}

void func_L01_013C48(void)
{
    VEC3 target;
    VEC3 toFocus;
    VEC3 center;
    VEC3 lookAt;
    VEC3 toLookAt;
    VEC3 local;
    VEC3 direction;
    float distance;
    float pitch;
    float yaw;
    float sinYaw;
    float cosYaw;
    float sinPitch;
    float cosPitch;
    const VEC3 *up = Row(&D_L01_002D5BA0.goal.basis, 1);
    const VEC3 *focus = &D_L01_002D5BA0.goal.focus;

    AddScaled(&target, &D_L01_002D5BA0.goal.target, up, 0.3f);

    AdvanceSpring(&D_L01_002D5BA0.goal.height, 15.0f * (1.0f / 25.0f), 0.606530666f);
    if (D_L01_002D5BA0.goal.side.goal == 0.0f)
        AdvanceSpring(&D_L01_002D5BA0.goal.side, 1.0f / 25.0f, 0.967216074f);
    else
        AdvanceSpring(&D_L01_002D5BA0.goal.side, 5.0f * (1.0f / 25.0f), 0.84648174f);
    AdvanceSpring(&D_L01_002D5BA0.goal.ahead, 5.0f * (1.0f / 25.0f), 0.84648174f);

    Sub(&toFocus, focus, &D_L01_002D5BA0.pos);
    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&toFocus, &D_L01_002D5BA0.goal.basis, &toFocus, 0);
    toFocus.y += D_L01_002D5BA0.goal.height.value - 0.3f;
    distance = Length(&toFocus);
    if (distance > 0.001f)
        pitch = -asinf(toFocus.y / distance);
    else
        pitch = 0.0f;

    Copy(&D_L01_002D5BA0.goal.follow.goal, &target);
    UpdateVectorSpring(&D_L01_002D5BA0.goal.follow.value, &D_L01_002D5BA0.goal.follow.velocity, &D_L01_002D5BA0.goal.follow.goal,
                       40.0f * (1.0f / 25.0f), 0.263597101f);
    AdvanceSpring(&D_L01_002D5BA0.goal.blend, 8.0f * (1.0f / 25.0f), 0.765928328f);

    Lerp(&center, &D_L01_002D5BA0.goal.follow.value, focus, D_L01_002D5BA0.goal.blend.value);
    AddScaled2(&lookAt, &center, &D_L01_002D5BA0.left, D_L01_002D5BA0.goal.side.value * 0.25f,
               &D_L01_002D5BA0.forward, D_L01_002D5BA0.goal.ahead.value * 0.25f);
    Sub(&toLookAt, &lookAt, &D_L01_002D5BA0.pos);
    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&toLookAt, &D_L01_002D5BA0.goal.basis, &toLookAt, 0);
    D_L01_002D5BA0.goal.azimuth = atan2f(-toLookAt.z, -toLookAt.x);
    yaw = WrapAngle(-1.57079637f - D_L01_002D5BA0.goal.azimuth);

    cosYaw = cosf(yaw);
    sinYaw = SinFromCos(yaw, cosYaw);
    cosPitch = cosf(pitch);
    sinPitch = SinFromCos(pitch, cosPitch);
    local.x = cosPitch * sinYaw;
    local.y = -sinPitch;
    local.z = cosPitch * cosYaw;
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&direction, &D_L01_002D5BA0.goal.basis, &local);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&D_L01_002D5BA0.left, &D_L01_002D5BA0.up, &direction, Row(&D_L01_002D5BA0.goal.basis, 1));
    Set(&D_L01_002D5BA0.forward, direction.x, direction.y, direction.z);
}
