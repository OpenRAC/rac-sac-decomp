/* func_L02_00DB68 -- 3456 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the camera drift with the player: the movement of the target since the last frame
 * turns the camera around it, and tilts it so that the target keeps its height on screen.
 * The per-frame update of the camera driver that follows it is kept in the same unit.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CameraBasis {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
} CameraBasis;

typedef struct CameraProperty {
    float value;                    /* 0x00 */
    float speed;                    /* 0x04 */
    float goal;                     /* 0x08 */
    int priority;                   /* 0x0C */
    int blend;                      /* 0x10 */
} CameraProperty;

typedef struct CameraSpring {
    float value;
    float velocity;
    float goal;
} CameraSpring;

typedef struct CameraTarget {
    VEC3 position;                  /* 0x00 */
    char pad_0C[0x0C];
    VEC3 goal;                      /* 0x18 */
} CameraTarget;

typedef struct CameraDriver {
    char pad_000[0x30];
    VEC3 position;                  /* 0x030 */
    char pad_03C[4];
    unsigned char unk_40_0 : 3;     /* 0x040 */
    unsigned char active : 1;
    unsigned char adjusting : 1;
    unsigned char unk_40_5 : 1;
    unsigned char facing : 1;
    unsigned char unk_40_7 : 1;
    unsigned char unk_41;           /* 0x041 */
    unsigned char unk_42_0 : 2;     /* 0x042 */
    unsigned char locked : 1;
    unsigned char unk_42_3 : 5;
    char pad_043[5];
    char pad_048[0x0C];
    CameraBasis basis;              /* 0x054 */
    CameraProperty distance;        /* 0x078 */
    CameraProperty height;          /* 0x08C */
    CameraProperty azimuth;         /* 0x0A0 */
    CameraProperty lookUp;          /* 0x0B4 */
    float elevation;                /* 0x0C8 */
    float currentDistance;          /* 0x0CC */
    float unk_D0;                   /* 0x0D0 */
    float scale;                    /* 0x0D4 */
    char pad_0D8[8];
    float lookUpVelocity;           /* 0x0E0 */
    float azimuthVelocity;          /* 0x0E4 */
    char pad_0E8[0x6C];
    float driftAzimuthScale;        /* 0x154 */
    CameraSpring drift;             /* 0x158 */
    float driftDistanceScale;       /* 0x164 */
    float driftDamping;             /* 0x168 */
    CameraTarget target;            /* 0x16C */
    char pad_190[0x2C];
    VEC3 targetDelta;               /* 0x1BC */
    char pad_1C8[0x0C];
    float inputAmount;              /* 0x1D4 */
    VEC3 facingDirection;           /* 0x1D8 */
    char pad_1E4[0xD0];
    float minDistance;              /* 0x2B4 */
    char pad_2B8[0x9C];
    float goalAzimuth;              /* 0x354 */
    float goalLookUp;               /* 0x358 */
} CameraDriver __attribute__((aligned(16)));

#define PI 3.14159274f
#define TWO_PI 6.28318548f
#define SPRING_SCALE (8.0f * (1.0f / 25.0f))
#define SPRING_STEP 0.765928328f

extern CameraDriver D_L02_00272020;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern float asinf(float x);
extern float fabsf(float x);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *n, float sine, float cosine);
extern float func_L01_00B3F0(const VEC3 *direction, const CameraBasis *basis);
extern void func_L01_00CBA8(void);
extern void func_L01_00CE18(void);
extern void func_L01_00D570(void);
extern void func_L01_00DA60(void);
extern void func_L01_00F550(void);
extern void func_L01_00F310(void);
extern void func_L01_00F658(void);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void SubScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x - b->x * s;
    out->y = a->y - b->y * s;
    out->z = a->z - b->z * s;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(squared);
}

static __inline__ void Project(VEC3 *out, const VEC3 *v, const VEC3 *n)
{
    Scale(out, Dot(v, n), n);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ unsigned char SameSign(float a, float b)
{
    return (a < 0.0f) == (b < 0.0f);
}

static __inline__ void Flatten(VEC3 *out, const VEC3 *v, const VEC3 *n)
{
    SubScaled(out, v, n, Dot(v, n));
}

static __inline__ void Split(VEC3 *across, VEC3 *along, const VEC3 *v, const VEC3 *n)
{
    Flatten(across, v, n);
    Sub(along, v, across);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    Scale(out, 1.0f / Length(v), v);
}

static __inline__ unsigned char SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float squared = Dot(v, v);

    if (squared < 9.53674316e-07f)
        return 0;
    Scale(out, length / sqrtf(squared), v);
    return 1;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float squared = 1.0f - cosine * cosine;
    float sine = sqrtf(squared);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > PI)
        angle -= TWO_PI;
    else if (angle < -PI)
        angle += TWO_PI;
    return angle;
}

static __inline__ float DampedStep(float delta, float *velocity, float scale, float step)
{
    float speed = (*velocity + delta * scale) * step;
    float next = speed + delta * step;

    *velocity = speed - next * scale;
    return next;
}

static __inline__ float DampedSpring(float value, float *velocity, float goal, float scale, float step)
{
    return DampedStep(value - goal, velocity, scale, step) + goal;
}

static __inline__ void UpdateSpring(CameraSpring *spring, float scale, float step)
{
    spring->value = DampedSpring(spring->value, &spring->velocity, spring->goal, scale, step);
}

static __inline__ float LimitDrift(float value, float limit)
{
    return SameSign(value, limit) ? (fabsf(value) > fabsf(limit) ? limit : value) : 0.0f;
}

static __inline__ void DampedAngleSpring(float *value, float *velocity, float goal, float scale, float step)
{
    *value = WrapAngle(DampedStep(WrapAngle(*value - goal), velocity, scale, step) + goal);
}

static __inline__ float Clamp(float value, float low, float high)
{
    float bound = value + low + fabsf(low - value);

    high += high;
    return (bound + high - fabsf(high - bound)) * 0.25f;
}

static __inline__ unsigned char IsActive(const CameraDriver *driver)
{
    return driver->active;
}

static __inline__ unsigned char IsAdjusting(const CameraDriver *driver)
{
    return driver->adjusting;
}

static __inline__ unsigned char HasFlag5(const CameraDriver *driver)
{
    return driver->unk_40_5;
}

static __inline__ unsigned char IsFacing(const CameraDriver *driver)
{
    return driver->facing;
}

static __inline__ unsigned char IsLocked(const CameraDriver *driver)
{
    return driver->locked;
}

static __inline__ int IsPassive(const CameraDriver *driver)
{
    return IsActive(driver) && !IsAdjusting(driver) && !HasFlag5(driver) && !IsLocked(driver);
}

void func_L02_00DB68(void)
{
    const CameraBasis *basis = &D_L02_00272020.basis;
    VEC3 focus;
    VEC3 lastFocus;
    VEC3 offset;
    VEC3 flat;
    VEC3 vertical;
    VEC3 direction;
    VEC3 side;
    VEC3 sight;
    VEC3 rise;
    VEC3 turnAxis;
    VEC3 moved;
    VEC3 cross;
    VEC3 slide;
    VEC3 slideMoved;
    VEC3 slideCross;

    AddScaled(&focus, &D_L02_00272020.target.position, &basis->up, 0.300000012f);
    Sub(&lastFocus, &focus, &D_L02_00272020.targetDelta);
    Sub(&offset, &D_L02_00272020.position, &lastFocus);
    Split(&flat, &vertical, &offset, &basis->up);
    if (!SetLength(&direction, &flat, 1.0f))
        return;

    if (D_L02_00272020.azimuth.blend == 2) {
        float goal;
        float drift;
        float turn;

        Scale(&side, D_L02_00272020.driftDistanceScale * D_L02_00272020.distance.value, &direction);
        Add(&sight, &lastFocus, &side);
        Sub(&rise, &sight, &focus);
        Flatten(&rise, &rise, &D_L02_00272020.basis.up);
        Cross(&turnAxis, &rise, &side);
        goal = atan2f(Dot(&D_L02_00272020.basis.up, &turnAxis), Dot(&rise, &side));
        D_L02_00272020.drift.goal = goal;
        UpdateSpring(&D_L02_00272020.drift, SPRING_SCALE, SPRING_STEP);
        drift = LimitDrift(D_L02_00272020.drift.value, goal);
        goal = Lerp(goal, drift, D_L02_00272020.driftDamping);
        turn = goal * D_L02_00272020.driftAzimuthScale;
        if (D_L02_00272020.inputAmount > 0.00999999978f) {
            D_L02_00272020.adjusting = 0;
            D_L02_00272020.unk_40_5 = 0;
        }
        if (IsPassive(&D_L02_00272020) || IsFacing(&D_L02_00272020)) {
            float last;
            float facing;

            facing = WrapAngle(func_L01_00B3F0(&D_L02_00272020.facingDirection, &D_L02_00272020.basis) - PI);
            last = D_L02_00272020.azimuth.value;
            DampedAngleSpring(&D_L02_00272020.azimuth.value, &D_L02_00272020.azimuthVelocity, facing,
                              SPRING_SCALE, SPRING_STEP);
            D_L02_00272020.goalAzimuth = WrapAngle(D_L02_00272020.goalAzimuth
                                                   + (D_L02_00272020.azimuth.value - last));
        } else {
            D_L02_00272020.azimuth.value += turn;
            D_L02_00272020.goalAzimuth = WrapAngle(D_L02_00272020.goalAzimuth + turn);
            D_L02_00272020.azimuthVelocity = 0.0f;
        }
    }

    if (D_L02_00272020.lookUp.blend == 2) {
        float elevation = D_L02_00272020.elevation;
        float distance = D_L02_00272020.distance.value;
        float height = D_L02_00272020.height.value - 0.300000012f;
        float scale = D_L02_00272020.scale;
        float cosine;
        float sine;
        float length;
        float reach;
        float riseTilt;
        float tilt;
        float range;
        float low;
        float high;

        Cross(&side, &D_L02_00272020.basis.up, &offset);
        Normalize(&side, &side);
        cosine = cosf(elevation);
        sine = SineFromCosine(elevation, cosine);
        RotateVec3__FP4VEC3PC4VEC3T1ff(&sight, &offset, &side, sine * distance + cosine * height,
                                       cosine * distance - sine * height);
        length = Length(&offset);

        Project(&rise, &D_L02_00272020.targetDelta, &D_L02_00272020.basis.up);
        SubScaled(&moved, &sight, &rise, length);
        reach = Length(&moved);
        Cross(&cross, &rise, &sight);
        riseTilt = asinf(Dot(&cross, &side) * scale / reach);

        Sub(&slide, &D_L02_00272020.targetDelta, &rise);
        SetLength(&slide, &flat, -Length(&slide));
        Scale(&slideMoved, scale, &sight);
        SubScaled(&slideMoved, &slideMoved, &slide, length);
        reach = Length(&slideMoved);
        Cross(&slideCross, &slide, &sight);
        tilt = riseTilt + asinf(Dot(&slideCross, &side) * scale / reach);

        range = D_L02_00272020.elevation - D_L02_00272020.lookUp.value;
        if (range > 0.0f) {
            low = 0.0f;
            high = range;
        } else {
            low = range;
            high = 0.0f;
        }
        if (tilt < low || tilt > high)
            tilt = Clamp(tilt, low, high);
        if (D_L02_00272020.currentDistance < D_L02_00272020.minDistance * 1.5f) {
            float step = range + DampedStep(-range, &D_L02_00272020.lookUpVelocity, SPRING_SCALE, SPRING_STEP);
            if (fabsf(step) < fabsf(tilt))
                D_L02_00272020.lookUpVelocity = step;
            else
                tilt = step;
        } else {
            D_L02_00272020.lookUpVelocity = 0.0f;
        }
        D_L02_00272020.lookUp.value += tilt;
        D_L02_00272020.goalLookUp += tilt;
    }
}

static __inline__ void SnapTarget(CameraTarget *target)
{
    target->position = target->goal;
}

void func_L02_00E878(void)
{
    func_L01_00CBA8();
    func_L01_00CE18();
    func_L01_00D570();
    SnapTarget(&D_L02_00272020.target);
    func_L01_00DA60();
    func_L01_00F550();
    func_L01_00F310();
    func_L01_00F658();
}
